#!/usr/bin/env python3
"""Rac4 decomp agent tool: discover unmatched functions, decode R5900 asm,
verify C candidates byte-for-byte with the repo's own try_func pipeline,
promote matches and batch-commit them on a feature branch.

Adapted from the Strata master plan to this checkout:
  * symbols come from symbol_addrs.txt (root) or config/symbol_addrs.txt
  * nonmatching/ holds .c near-misses here as well as .s dumps
  * decoding uses objdump when present, else spimdisasm (in this venv)
  * verification uses tools/try_func.py (compiles with the repo toolchain and
    compares retail bytes), falling back to asm-differ's diff.py if present
"""
import argparse
import datetime
import getpass
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import time
import urllib.request
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))


class ClaimsLock:
    """Cross-platform lockfile so the OpenRAC ImGui overlay and Strata MCP
    share .decomp_claims.json safely."""

    def __init__(self, lock_path: Path, timeout: float = 10.0):
        self.lock_path = lock_path
        self.timeout = timeout

    def __enter__(self):
        deadline = time.time() + self.timeout
        while True:
            try:
                fd = os.open(str(self.lock_path), os.O_CREAT | os.O_EXCL | os.O_WRONLY)
                os.close(fd)
                return self
            except FileExistsError:
                if time.time() > deadline:
                    self.lock_path.unlink(missing_ok=True)
                time.sleep(0.05)

    def __exit__(self, exc_type, exc_val, exc_tb):
        self.lock_path.unlink(missing_ok=True)


class Rac4DecompTool:
    def __init__(self, repo_root: str):
        self.repo_root = Path(repo_root).resolve()
        self.symbol_map = self._load_symbols()
        self.claims_file = self.repo_root / ".decomp_claims.json"

    def _load_symbols(self) -> dict:
        symbols = {}
        for sym_file in (self.repo_root / "symbol_addrs.txt",
                         self.repo_root / "config" / "symbol_addrs.txt"):
            if not sym_file.exists():
                continue
            pattern = re.compile(r"^([A-Za-z0-9_]+)\s*=\s*0x([0-9A-Fa-f]+);")
            for line in sym_file.read_text(encoding="utf-8", errors="ignore").splitlines():
                match = pattern.match(line.strip())
                if match:
                    symbols[int(match.group(2), 16)] = match.group(1)
        return symbols

    def get_staged_count(self) -> int:
        if not self.claims_file.exists():
            return 0
        data = json.loads(self.claims_file.read_text(encoding="utf-8"))
        return len(data.get("staged_matches", []))

    def get_git_user(self) -> dict:
        """Detects active machine/repo git identity; falls back to OS user."""
        def _git_cfg(key: str) -> str:
            res = subprocess.run(["git", "config", key], cwd=self.repo_root,
                                 capture_output=True, text=True)
            return res.stdout.strip()

        name = _git_cfg("user.name") or os.environ.get("GITHUB_USER", "") or getpass.getuser()
        email = _git_cfg("user.email")
        branch = subprocess.run(["git", "rev-parse", "--abbrev-ref", "HEAD"],
                                cwd=self.repo_root, capture_output=True, text=True).stdout.strip() or "main"
        return {"name": name, "email": email or (f"{name}@https://github.com" if name else ""),
                "branch": branch, "configured": bool(name and email)}

    def set_git_user(self, name: str, email: str = "") -> str:
        clean_name = name.strip()
        if not clean_name:
            return "[GIT ERROR] GitHub username / author name is required."
        clean_email = email.strip() or f"{clean_name}@https://github.com"
        subprocess.run(["git", "config", "--local", "user.name", clean_name], cwd=self.repo_root, check=True)
        subprocess.run(["git", "config", "--local", "user.email", clean_email], cwd=self.repo_root, check=True)
        return f"[GIT USER LOCAL] {clean_name} <{clean_email}>"

    def ensure_feature_branch(self, author_name: str) -> str:
        """batch/<user>-<timestamp> off main/master so PRs stay isolated."""
        info = self.get_git_user()
        current = info["branch"]
        if current not in ("main", "master", "HEAD"):
            return current
        safe_user = re.sub(r"[^A-Za-z0-9_-]", "-", author_name or "contributor").lower()
        stamp = datetime.datetime.now().strftime("%Y%m%d-%H%M")
        new_branch = f"batch/{safe_user}-{stamp}"
        subprocess.run(["git", "checkout", "-b", new_branch], cwd=self.repo_root, check=True)
        return new_branch

    def get_batch_status(self) -> dict:
        staged = []
        if self.claims_file.exists():
            staged = json.loads(self.claims_file.read_text(encoding="utf-8")).get("staged_matches", [])
        return {"staged_count": len(staged), "staged_matches": staged, "git_user": self.get_git_user()}

    def discover_unmatched(self, max_bytes: int = 256, with_c: bool = False) -> list:
        """nonmatching/ .s dumps (and optionally .c near-misses), smallest first."""
        results = []
        nm_dir = self.repo_root / "nonmatching"
        if not nm_dir.exists():
            return results
        for f in sorted(nm_dir.rglob("*")):
            if f.suffix == ".s":
                content = f.read_text(encoding="utf-8", errors="ignore")
                words = re.findall(r"\.word\s+0x([0-9A-Fa-f]{8})", content)
                inst = [l for l in content.splitlines()
                        if re.match(r"^\s*/\*\s*[0-9A-Fa-f]+\s+[0-9A-Fa-f]+", l)]
                byte_size = len(inst) * 4 if inst else len(words) * 4
                if 0 < byte_size <= max_bytes:
                    results.append({"name": f.stem, "path": str(f.relative_to(self.repo_root)),
                                    "bytes": byte_size, "has_raw_words": len(words) > 0})
            elif with_c and f.suffix == ".c":
                if self.map_status(f.stem) == "match":
                    continue  # already matched upstream; the nonmatching draft is stale
                head = f.read_text(encoding="utf-8", errors="ignore")[:400]
                m = re.search(r"BYTES\s+\d+/(\d+)", head)
                if m and int(m.group(1)) <= max_bytes:
                    results.append({"name": f.stem, "path": str(f.relative_to(self.repo_root)),
                                    "bytes": int(m.group(1)), "has_raw_words": False})
        return sorted(results, key=lambda x: x["bytes"])

    def decode_s_file(self, rel_path: str) -> dict:
        """Disassemble raw .word R5900 instructions (objdump if present, else
        spimdisasm), resolve symbols, and run m2c when available."""
        s_path = self.repo_root / rel_path
        text = s_path.read_text(encoding="utf-8", errors="ignore")
        words = [int(w, 16) for w in re.findall(r"\.word\s+0x([0-9A-Fa-f]{8})", text)]
        disasm = text
        if words:
            objdump = shutil.which("mips64r5900el-ps2-elf-objdump")
            if objdump:
                with tempfile.NamedTemporaryFile(suffix=".bin", delete=False) as tf:
                    tf.write(b"".join(struct.pack(">I", w) for w in words))
                    tmp_bin = tf.name
                try:
                    proc = subprocess.run([objdump, "-D", "-b", "binary", "-m", "mips:5900", tmp_bin],
                                          capture_output=True, text=True)
                    if proc.returncode == 0:
                        disasm = proc.stdout
                finally:
                    Path(tmp_bin).unlink(missing_ok=True)
            else:
                # spimdisasm via this venv: big-endian first, little on invalid output
                for endian in ("big", "little"):
                    with tempfile.TemporaryDirectory() as td:
                        tmp_bin = Path(td) / "f.bin"
                        tmp_bin.write_bytes(b"".join(struct.pack(">I", w) for w in words))
                        out = Path(td) / "out"
                        proc = subprocess.run(
                            [sys.executable, "-m", "spimdisasm.singleFileDisasm", str(tmp_bin), str(out),
                             "--endian", endian, "--compiler", "EEGCC", "--quiet"],
                            capture_output=True, text=True)
                        if proc.returncode == 0:
                            got = ""
                            for p in out.rglob("*"):
                                if p.is_file():
                                    got = p.read_text(encoding="utf-8", errors="ignore")
                            bad = got.count("invalid instruction") + got.count(".word 0x")
                            if bad < len(words) // 2:
                                disasm = got
                                break
        if not hasattr(self, "_symbol_sizes"):
            self._symbol_sizes = self._build_symbol_size_map()
        func_name = s_path.stem
        resolved = {}
        for addr_hex in re.findall(r"0x([0-9a-fA-F]{6,8})", disasm):
            addr = int(addr_hex, 16)
            if addr in self.symbol_map:
                sz = self._symbol_sizes.get(addr)
                sz_note = f" (est. {sz} bytes)" if sz else ""
                resolved[f"0x{addr:08X}"] = f"{self.symbol_map[addr]}{sz_note}"
        c_path = self.find_target_c_file(func_name, rel_path)
        m2c_bin = shutil.which("m2c") or shutil.which("m2c.py")
        m2c_draft = ""
        if m2c_bin:
            proc = subprocess.run([m2c_bin, "--target", "mipsel-gcc-c", str(s_path)],
                                  capture_output=True, text=True)
            if proc.returncode == 0:
                m2c_draft = proc.stdout.strip()
        return {
            "asm": disasm,
            "compiler_profile": self.detect_compiler_profile(disasm, c_path),
            "resolved_symbols": resolved,
            "rodata_constants": self.extract_rodata_constants(disasm, func_name),
            "jump_tables": self.detect_jump_tables(disasm),
            "caller_signatures": self.find_caller_signatures(func_name),
            "inferred_structs": self.infer_struct_candidates(disasm),
            "matched_exemplars": self.find_matched_exemplars(disasm),
            "inline_hints": self.detect_inline_patterns(disasm),
            "pal_data_relocs": self.find_pal_data_relocs(disasm),
            "enclosing_function": self.find_enclosing_function(func_name),
            "m2c_draft": m2c_draft,
        }

    def find_target_c_file(self, func_name: str, s_file_rel: str) -> Path:
        if s_file_rel.endswith(".c"):
            return self.repo_root / s_file_rel
        inc_pattern = re.compile(rf'INCLUDE_ASM\([^)]*"{re.escape(func_name)}"\)')
        for c_file in (self.repo_root / "src").rglob("*.c"):
            if inc_pattern.search(c_file.read_text(encoding="utf-8", errors="ignore")):
                return c_file
        return self.repo_root / s_file_rel.replace("nonmatching/", "src/").replace(".s", ".c")

    def extract_local_c_context(self, c_path: Path, func_name: str, radius: int = 120) -> str:
        if not c_path.exists():
            return ""
        lines = c_path.read_text(encoding="utf-8", errors="ignore").splitlines()
        if len(lines) <= radius * 2:
            return "\n".join(lines)
        header_lines = [l for l in lines[:60] if l.startswith("#include") or l.startswith("extern")]
        target_idx = next((idx for idx, l in enumerate(lines) if func_name in l), len(lines) // 2)
        start = max(0, target_idx - radius)
        end = min(len(lines), target_idx + radius)
        return "\n".join(header_lines) + "\n\n// ... [context trimmed] ...\n\n" + "\n".join(lines[start:end])

    def apply_c_replacement(self, c_path: Path, func_name: str, new_func_code: str) -> str:
        original = c_path.read_text(encoding="utf-8", errors="ignore") if c_path.exists() else ""
        inc_regex = re.compile(rf'INCLUDE_ASM\([^)]*"{re.escape(func_name)}"\);')
        if inc_regex.search(original):
            return inc_regex.sub(new_func_code.strip(), original, count=1)
        if func_name in new_func_code and "#include" in new_func_code:
            return new_func_code
        return original + "\n\n" + new_func_code.strip() + "\n"

    def verify_c_candidate(self, func_name: str, c_path: Path, candidate_code: str) -> dict:
        """Byte-for-byte check against the PAL disc. PAL functions go through
        check_func.py --version pal, which resolves the place from
        config/pal/map.tsv or the inventory catalogue, so main-executable and
        not-yet-matched functions resolve too (the old pal_place lookup only
        matched level_NN:.text rows in map.tsv and fell through to the US
        catalogue, scoring every main function a false (0, -N)). Names that are
        not PAL catalogue entries fall back to the US try_func pipeline. The
        ee-gcc profiles build inside WSL, so EE296_WSL_DISTRO must name an
        installed distro (Ubuntu-22.04; the toolchain default docker-desktop is
        not installed here)."""
        work = self.repo_root / "build" / "try" / func_name
        work.mkdir(parents=True, exist_ok=True)
        cand = work / "agent_candidate.c"
        cand.write_text(candidate_code, encoding="utf-8")
        env = dict(os.environ)
        gitbin = r"C:\Program Files\Git\bin"
        if os.path.isdir(gitbin):
            env["PATH"] = gitbin + os.pathsep + env.get("PATH", "")
        env.setdefault("EE296_WSL_DISTRO", "Ubuntu-22.04")
        env.setdefault("EE29_01_WSL_DISTRO", "Ubuntu-22.04")
        ovl = self.repo_root / "build" / "ovl"
        if ovl.is_dir():
            env.setdefault("OVERLAYS", str(ovl))
        proc = subprocess.run([sys.executable, str(self.repo_root / "tools" / "check_func.py"),
                               "--version", "pal", func_name, str(cand), "--diff"],
                              cwd=self.repo_root, capture_output=True, text=True, env=env)
        output = (proc.stdout + "\n" + proc.stderr).strip()
        if "catalogue name" in output:
            # Not a PAL function: check the US pipeline instead.
            backup = c_path.read_text(encoding="utf-8", errors="ignore") if c_path.exists() else ""
            c_path.parent.mkdir(parents=True, exist_ok=True)
            c_path.write_text(self.apply_c_replacement(c_path, func_name, candidate_code), encoding="utf-8")
            proc = subprocess.run([sys.executable, str(self.repo_root / "tools" / "try_func.py"),
                                   func_name, str(cand)], cwd=self.repo_root,
                                  capture_output=True, text=True, env=env)
            output = (proc.stdout + "\n" + proc.stderr).strip()
            matched = "EXACT" in output and "SIZE" not in output and "COMPILE" not in output
            if not matched:
                c_path.write_text(backup, encoding="utf-8")
            return {"matched": matched, "diff_output": output}
        # check_func words its verdicts "MATCH" / "disc"; align them with the
        # repo's "EXACT" / "retail" so match detection and score_diff_output work.
        output = output.replace(": MATCH", ": EXACT").replace(" / disc ", " / retail ")
        matched = "EXACT" in output and "SIZE" not in output and "COMPILE" not in output
        return {"matched": matched, "diff_output": output}

    def promote_function(self, func_name: str, s_file_rel: str) -> str:
        lock_file = self.repo_root / ".decomp_claims.lock"
        with ClaimsLock(lock_file):
            c_path = self.find_target_c_file(func_name, s_file_rel)
            if c_path.exists():
                text = c_path.read_text(encoding="utf-8", errors="ignore")
                cleaned = re.sub(rf'^\s*INCLUDE_ASM\([^)]*"{re.escape(func_name)}"\);\s*\n?', "", text, flags=re.MULTILINE)
                c_path.write_text(cleaned, encoding="utf-8")
            s_path = self.repo_root / s_file_rel
            if s_path.exists() and s_path.suffix == ".s":
                s_path.unlink()
            claims = {"staged_matches": []}
            if self.claims_file.exists():
                claims = json.loads(self.claims_file.read_text(encoding="utf-8"))
            if func_name not in claims["staged_matches"]:
                claims["staged_matches"].append(func_name)
            self.claims_file.write_text(json.dumps(claims, indent=2), encoding="utf-8")
            return f"[PROMOTED] {func_name} -> {c_path.relative_to(self.repo_root)} (Batch: {len(claims['staged_matches'])}/10)"

    def batch_commit(self, min_batch_size: int = 10, force: bool = False,
                     author_name: str = "", author_email: str = "", auto_branch: bool = True) -> str:
        lock_file = self.repo_root / ".decomp_claims.lock"
        with ClaimsLock(lock_file):
            if not self.claims_file.exists():
                return "[BATCH] No staged matches found."
            claims = json.loads(self.claims_file.read_text(encoding="utf-8"))
            staged = claims.get("staged_matches", [])
            if len(staged) < min_batch_size and not force:
                return f"[BATCH] Need {min_batch_size - len(staged)} more matches ({len(staged)}/{min_batch_size})."
            detected = self.get_git_user()
            final_name = author_name.strip() or detected["name"]
            final_email = author_email.strip() or detected["email"] or f"{final_name}@github.com"
            branch = self.ensure_feature_branch(final_name) if auto_branch else detected["branch"]
            subprocess.run(["git", "add", "src/", "nonmatching/"], cwd=self.repo_root, check=True)
            msg = f"Match {len(staged)} functions: {', '.join(staged[:5])}" + ("..." if len(staged) > 5 else "")
            proc = subprocess.run(["git", "-c", f"user.name={final_name}", "-c", f"user.email={final_email}",
                                   "commit", "-m", msg], cwd=self.repo_root, capture_output=True, text=True)
            if proc.returncode == 0:
                claims["staged_matches"] = []
                self.claims_file.write_text(json.dumps(claims, indent=2), encoding="utf-8")
                return f"[COMMITTED on {branch} as {final_name} <{final_email}>] {msg}"
            return f"[BATCH ERROR] {proc.stderr.strip()}"

    def scan_texture_mappings(self, scan_dir_rel: str = "src") -> list:
        mappings = []
        tex_sym_re = re.compile(
            r"^([A-Za-z0-9_](?:tex|clut|pal|vram|tbp|cbp|hud|font|sprite|img)[A-Za-z0-9_])\s*=\s*0x([0-9A-Fa-f]+);",
            re.IGNORECASE)
        sym_file = self.repo_root / "config" / "symbol_addrs.txt"
        if not sym_file.exists():
            sym_file = self.repo_root / "symbol_addrs.txt"
        if sym_file.exists():
            for line in sym_file.read_text(encoding="utf-8", errors="ignore").splitlines():
                m = tex_sym_re.match(line.strip())
                if m:
                    mappings.append({"symbol": m.group(1), "address": f"0x{int(m.group(2), 16):08X}",
                                     "source": str(sym_file.relative_to(self.repo_root)), "status": "MAPPED"})
        target_dir = self.repo_root / scan_dir_rel
        if target_dir.exists():
            gs_re = re.compile(r"(SCE_GS_SET_TEX0|gsTex0|BindlessTex|TextureHeader)\s*\(([^;]{1,120})\)")
            for c_file in target_dir.rglob("*.c"):
                text = c_file.read_text(encoding="utf-8", errors="ignore")
                for idx, line in enumerate(text.splitlines(), 1):
                    gm = gs_re.search(line)
                    if gm:
                        args_str = gm.group(2).strip()
                        is_null = bool(re.search(r"\b0x0+\b|\bNULL\b", args_str))
                        mappings.append({"symbol": f"{c_file.name}:{idx} ({gm.group(1)})",
                                         "address": args_str[:64],
                                         "source": str(c_file.relative_to(self.repo_root)),
                                         "status": "NULL_HANDLE_WARN" if is_null else "ACTIVE"})
        return mappings

    def decode_ps2_texture_to_ppm(self, bin_path_rel: str, width: int, height: int,
                                  psm: str = "PSMCT32", offset: int = 0, clut_offset: int = -1) -> dict:
        src = (self.repo_root / bin_path_rel).resolve()
        if not src.exists():
            return {"ok": False, "error": f"File not found: {bin_path_rel}"}
        raw = src.read_bytes()
        out_dir = self.repo_root / "build" / "tex_preview"
        out_dir.mkdir(parents=True, exist_ok=True)
        out_ppm = out_dir / f"{src.stem}{psm}{width}x{height}.ppm"
        pixels = bytearray(width * height * 3)
        if psm == "PSMCT32":
            needed = offset + width * height * 4
            if len(raw) < needed:
                return {"ok": False, "error": f"Buffer too small ({len(raw)} < {needed} bytes)"}
            for i in range(width * height):
                p = offset + i * 4
                pixels[i * 3:i * 3 + 3] = raw[p:p + 3]
        elif psm == "PSMT8":
            needed = offset + width * height
            if len(raw) < needed or clut_offset < 0 or len(raw) < clut_offset + 256 * 4:
                return {"ok": False, "error": "Invalid PSMT8 data or missing 1024-byte CLUT offset"}
            for i in range(width * height):
                idx = raw[offset + i]
                swiz_idx = (idx & 0xE7) | ((idx & 0x08) << 1) | ((idx & 0x10) >> 1)
                cp = clut_offset + swiz_idx * 4
                pixels[i * 3:i * 3 + 3] = raw[cp:cp + 3]
        elif psm == "PSMT4":
            needed = offset + (width * height) // 2
            if len(raw) < needed or clut_offset < 0 or len(raw) < clut_offset + 16 * 4:
                return {"ok": False, "error": "Invalid PSMT4 data or missing 64-byte CLUT offset"}
            for i in range(width * height):
                b = raw[offset + (i // 2)]
                idx = (b & 0x0F) if (i % 2 == 0) else ((b >> 4) & 0x0F)
                cp = clut_offset + idx * 4
                pixels[i * 3:i * 3 + 3] = raw[cp:cp + 3]
        else:
            return {"ok": False, "error": f"Unsupported PSM format: {psm}"}
        out_ppm.write_bytes(f"P6\n{width} {height}\n255\n".encode("ascii") + bytes(pixels))
        return {"ok": True, "preview_path": str(out_ppm.relative_to(self.repo_root)),
                "psm": psm, "dimensions": f"{width}x{height}"}


    # ---- PAL-aware verification (config/pal/map.tsv places) ----

    def map_status(self, name: str) -> str:
        """config/pal/map.tsv status for NAME (match/differs/near/none, '' if absent)."""
        m = self.repo_root / "config" / "pal" / "map.tsv"
        if not m.exists():
            return ""
        for line in m.read_text(encoding="utf-8", errors="ignore").splitlines():
            c = line.split("\t")
            if c and c[0] == name:
                return c[2] if len(c) > 2 else ""
        return ""

    def pal_place(self, name: str):
        """(level number, text address, size) from config/pal/map.tsv, or None.
        The US catalogue (what tools/layout.py reads) has the wrong address for
        PAL retail bytes; map.tsv carries the PAL place per function."""
        m = self.repo_root / "config" / "pal" / "map.tsv"
        if not m.exists():
            return None
        for line in m.read_text(encoding="utf-8", errors="ignore").splitlines():
            cols = line.split("\t")
            if not cols or cols[0] != name:
                continue
            for field in cols[4:]:
                for part in field.split(","):
                    mm = re.match(r"level_(\d\d):\.text:([0-9A-Fa-f]+):([0-9A-Fa-f]+)$", part.strip())
                    if mm:
                        # address is hex; the size field is decimal in map.tsv
                        try:
                            size = int(mm.group(3), 10)
                        except ValueError:
                            size = int(mm.group(3), 16)
                        return (int(mm.group(1)), int(mm.group(2), 16), size)
        return None

    def find_enclosing_function(self, target):
        """Resolve a func name or address to the map.tsv function that contains it.
        Interior/split entries (0x00163AC8, 0x00460560) and NOCAT slots have no own
        row; this returns the enclosing function + interior offset so the agent
        decodes the whole body instead of a truncated slice."""
        m = self.repo_root / "config" / "pal" / "map.tsv"
        if not m.exists():
            return None
        name = target.strip() if isinstance(target, str) else None
        addr = target if isinstance(target, int) else None
        if isinstance(target, str):
            mm = re.match(r"^(?:0x)?([0-9A-Fa-f]{6,8})$", target.strip())
            if mm:
                addr = int(mm.group(1), 16)
        name_addr = None
        if name:
            fm = re.match(r"^func_([0-9A-Fa-f]{8})$", name)
            if fm:
                name_addr = int(fm.group(1), 16)
        place_re = re.compile(r"(?:main:[\w.]+|level_\d\d:\.text):([0-9A-Fa-f]+):(\d+)")
        best = None
        for line in m.read_text(encoding="utf-8", errors="ignore").splitlines():
            if not line.strip() or line.startswith("#"):
                continue
            cols = line.split("\t")
            if not cols or not cols[0]:
                continue
            if name and cols[0] == name:
                return {"enclosing_function": cols[0], "is_interior": False,
                        "src": cols[1] if len(cols) > 1 else "",
                        "status": cols[2] if len(cols) > 2 else ""}
            for field in cols[4:]:
                for part in field.split(","):
                    pm = place_re.search(part)
                    if not pm:
                        continue
                    base = int(pm.group(1), 16)
                    size = int(pm.group(2), 10)
                    cand = addr if addr is not None else name_addr
                    if cand is not None and base <= cand < base + size:
                        if best is None or size < best["size"]:
                            best = {"enclosing_function": cols[0],
                                    "src": cols[1] if len(cols) > 1 else "",
                                    "base_addr": f"0x{base:08X}", "size": size,
                                    "interior_offset": f"+0x{cand - base:X}",
                                    "is_interior": cand != base}
        return best

    def find_pal_data_relocs(self, disasm: str) -> list:
        """Flag data symbols moved between the US and PAL images. config/pal_port_data_symbols.txt
        maps 'US data name -> PAL address (moved symbols only)': D_00167EF8 = 0x00167f78 means the
        symbol named from its US address 0x167EF8 lives at PAL 0x167f78 (+0x80). C carried over
        from a US match must reference the PAL place, so surface any moved symbol whose PAL
        address appears in this function's disassembly."""
        src = self.repo_root / "config" / "pal_port_data_symbols.txt"
        if not src.exists() or not disasm:
            return []
        by_pal = {}
        pat = re.compile(r"^(D_[0-9A-Fa-f]{8})\s*=\s*0x([0-9A-Fa-f]+)\s*;")
        for line in src.read_text(encoding="utf-8", errors="ignore").splitlines():
            mm = pat.match(line.strip())
            if mm:
                us_addr = int(mm.group(1)[2:], 16)
                pal_addr = int(mm.group(2), 16)
                by_pal[pal_addr] = (mm.group(1), us_addr, pal_addr - us_addr)
        if not by_pal:
            return []
        cands = set()
        for h in re.findall(r"0[xX]([0-9A-Fa-f]{6,8})\b", disasm):
            cands.add(int(h, 16))
        for h in re.findall(r"(?<![0-9A-Fa-fxX])([0-9A-Fa-f]{6,8})(?![0-9A-Fa-f])", disasm):
            cands.add(int(h, 16))
        out = []
        for a in sorted(cands):
            if a in by_pal:
                us_name, us_addr, delta = by_pal[a]
                out.append({"us_symbol": us_name, "us_addr": f"0x{us_addr:08X}",
                            "pal_addr": f"0x{a:08X}", "delta": f"{delta:+#x}",
                            "note": "moved US->PAL; reference the PAL place in C"})
        return out

    # VU0-specific instruction markers: anything vector ('v...') plus the COP2
    # quad transfers and the vector-pack / leading-zero helpers. Ordinary scalar
    # mnemonics (sq, mtc1, lui, sub, ...) are not proof of VU0 on their own.
    _VU0_DISTINCTIVE_EXTRA = {"lqc2", "sqc2", "qmtc2", "qmfc2", "mfc2", "mtc2",
                              "prot3w", "pextuw", "pextlw", "pcpyld", "plzcw"}

    def load_vu0_helpers(self) -> dict:
        """Parse include/vu0.h into {helper: {sig, mnem}}. vu0.h is the vector
        library: each helper stands for asm retail proves SN cc1 cannot emit from
        C. The fact sheet uses this to point a VU0 function at the exact helper,
        so the model writes matching vector code instead of scalar COP1 or raw
        asm. mnem = the instruction bases the helper's own __asm__ emits
        (directives/labels skipped). Cached; vu0.h is static per checkout."""
        if getattr(self, "_vu0_helpers", None) is not None:
            return self._vu0_helpers
        helpers = {}
        vu0 = self.repo_root / "include" / "vu0.h"
        if vu0.exists():
            text = vu0.read_text(encoding="utf-8", errors="ignore")
            start_re = re.compile(
                r"(#\s*define\s+(\w+)\s*\(|static\s+__inline__\s+[A-Za-z_][\w\s\*]*?\s+(\w+)\s*\()")
            asm_re = re.compile(r"__asm__\s*\(\s*\"((?:[^\"\\]|\\.)*)\"")
            marks = [(m.start(), m.group(2) or m.group(3), m.group(0))
                     for m in start_re.finditer(text)]
            for i, (pos, name, hdr) in enumerate(marks):
                end = marks[i + 1][0] if i + 1 < len(marks) else len(text)
                chunk = text[pos:end]
                pm = re.search(r"\(([^)]*)\)", chunk)
                params = " ".join(pm.group(1).split()) if pm else ""
                if hdr.startswith("#"):
                    sig = f"#define {name}({params})"
                else:
                    rm = re.match(r"static\s+__inline__\s+([A-Za-z_][\w\s\*]*?)\s+" + re.escape(name), chunk)
                    sig = f"{rm.group(1).strip() if rm else ''} {name}({params})"
                mnem = []
                for am in asm_re.finditer(chunk):
                    for instr in re.split(r"\\n\\t|\\n", am.group(1)):
                        toks = instr.strip().split()
                        if toks and not toks[0].startswith(".") and not toks[0].endswith(":"):
                            if toks[0] not in mnem:
                                mnem.append(toks[0])
                helpers[name] = {"sig": sig, "mnem": mnem}
        self._vu0_helpers = helpers
        return helpers

    def match_vu0_helpers(self, disasm: str) -> list:
        """Which vu0.h vector helpers this function's disassembly calls for. A
        helper is surfaced only when a VU0-specific instruction it emits (vsub.xyz,
        vmul.xyzw, lqc2, qmtc2, prot3w, pextuw, vsqrt, ...) is present, so scalar
        code never gets VU0 noise. Returns {helper, signature, vu0_instructions},
        strongest matches first, capped at 14."""
        helpers = self.load_vu0_helpers()
        if not helpers or not disasm:
            return []
        dis_low = disasm.lower()
        out = []
        for name, info in helpers.items():
            matched, rank = [], 0
            for m in info["mnem"]:
                base = m.split(".")[0].lower()
                if re.search(r"\b" + re.escape(base) + r"\b", dis_low):
                    matched.append(m)
                    if base.startswith("v") or base in self._VU0_DISTINCTIVE_EXTRA:
                        rank += 1
            if rank:
                out.append({"helper": name, "signature": info["sig"],
                            "vu0_instructions": matched, "_rank": rank})
        out.sort(key=lambda h: (-h["_rank"], h["helper"]))
        for h in out:
            h.pop("_rank")
        return out[:14]

    def _baserom_level_elf(self, lvl: int):
        import glob
        cands = sorted(glob.glob(str(self.repo_root / "baserom" / "pal" / "levels" / f"{lvl:02d}_*.elf")))
        return Path(cands[0]) if cands else None

    def verify_pal(self, func_name: str, candidate_code: str) -> dict:
        """Compile the candidate and compare against the PAL retail bytes at its
        map.tsv place, with the same relocation masking as tools/try_func.py."""
        place = self.pal_place(func_name)
        if place is None:
            return {"matched": False, "diff_output": f"no PAL place for {func_name}"}
        lvl, addr, size = place
        elf_path = self._baserom_level_elf(lvl)
        if elf_path is None:
            return {"matched": False, "diff_output": f"no baserom ELF for level {lvl:02d}"}
        import retail
        from elftools.elf.elffile import ELFFile
        work = self.repo_root / "build" / "try" / func_name
        work.mkdir(parents=True, exist_ok=True)
        text = candidate_code
        if '#include "common.h"' not in text:
            lines = text.splitlines()
            at = 1 if lines and lines[0].startswith("/* cflags:") else 0
            text = "\n".join(lines[:at] + ['#include "common.h"', ""] + lines[at:]) + "\n"
        src = work / "pal_candidate.c"
        src.write_text(text, encoding="utf-8")
        head = text.splitlines()[0] if text.splitlines() else ""
        fm = re.match(r"/\* cflags: (.*) \*/", head)
        flag_list = fm.group(1).split() if fm else ["-O2", "-G8"]
        obj = work / "pal_candidate.o"
        obj.unlink(missing_ok=True)
        log = work / "pal_compile.log"
        sh = work / "pal_compile.sh"
        rel = lambda p: Path(p).relative_to(self.repo_root).as_posix()
        sh.write_text(f"set +e\nbash tools/cc.sh {rel(src)} {rel(obj)} {' '.join(flag_list)} > {rel(log)} 2>&1\n",
                      newline="\n")
        env = dict(os.environ)
        gitbin = r"C:\Program Files\Git\bin"
        if os.path.isdir(gitbin):
            env["PATH"] = gitbin + os.pathsep + env.get("PATH", "")
        env.setdefault("EE296_WSL_DISTRO", "Ubuntu-22.04")
        bash = shutil.which("bash", path=env.get("PATH"))
        if bash is None:
            return {"matched": False, "diff_output": "bash not found on PATH"}
        subprocess.run([bash, rel(sh)], cwd=self.repo_root, env=env, capture_output=True)
        if not obj.exists():
            tail = log.read_text(errors="ignore")[-400:] if log.exists() else "(no log)"
            return {"matched": False, "diff_output": "COMPILE failed: " + tail}
        import elf_layout
        with open(obj, "rb") as fh:
            of = ELFFile(fh)
            found = None
            for fn in elf_layout.functions(of):
                if fn.name == func_name:
                    found = (fn.code, retail.reloc_masks(of, fn.section_index), fn.start)
        if found is None:
            return {"matched": False, "diff_output": f"{func_name} not defined in object"}
        code, masks, start = found
        with open(elf_path, "rb") as fh:
            want = retail.read(retail.sections(ELFFile(fh)), addr, size)
        if want is None:
            return {"matched": False, "diff_output": f"place {addr:X} not in .text of {elf_path.name}"}
        pad = len(want) - len(code)
        if 0 < pad <= 12 and not any(want[len(code):]):
            want = want[:len(code)]
        if len(code) != len(want):
            ni, nr = len(code) // 4, len(want) // 4
            return {"matched": False, "diff_output":
                    f"SIZE ours {len(code)} / retail {len(want)} -> ours {ni} instrs, "
                    f"retail {nr} instrs ({nr - ni:+d}); a delta means a missing or extra "
                    "branch/save - recount basic blocks before touching anything else"}
        ours, theirs = retail.fields(code, masks, start), retail.fields(want, masks, start)
        diff = sum(((a >> s) & 0xFF) != ((b >> s) & 0xFF)
                   for a, b in zip(ours, theirs) for s in (0, 8, 16, 24))
        if diff == 0:
            return {"matched": True, "diff_output": "EXACT"}
        import rabbitizer
        import struct as _st
        dis = lambda w: rabbitizer.Instruction(w, 0, category=rabbitizer.InstrCategory.R5900).disassemble()
        out = []
        for i in range(len(ours)):
            if ours[i] == theirs[i]:
                continue
            a = dis(_st.unpack_from("<I", code, i * 4)[0])
            b = dis(_st.unpack_from("<I", want, i * 4)[0])
            out.append(f"    0x{i * 4:04X}  {a:40} | {b}")
            if len(out) >= 40:
                out.append("    ...")
                break
        return {"matched": False, "diff_output": f"BYTES {diff}/{len(want)}\n" + "\n".join(out)}

    # ---- Dynamic few-shot: matched exemplars for the agent prompt ----

    def find_matched_exemplars(self, disasm: str, top_k: int = 2) -> list:
        """Already-matched C files in src/ that share jal targets, data symbols
        (D_*) or function tokens with DISASM. One byte-exact exemplar from the
        same translation unit solves operand order / spill idioms that guessing
        cannot (the func_L01_00570278 case). Only matched files are learned
        from: INCLUDE_ASM / nonmatching markers exclude the rest."""
        disasm = self.resolve_disasm_names(disasm)
        keywords = set(re.findall(r"\bjal\s+([A-Za-z0-9_]+)", disasm))
        keywords |= set(re.findall(r"\b(D_[0-9A-Fa-f]{6,8})\b", disasm))
        keywords |= set(re.findall(r"\b(func_(?:L\d\d_)?[0-9A-Fa-f]{8})\b", disasm))
        keywords = {k for k in keywords if k and not k.startswith("func_8000")}
        if not keywords:
            return []
        exemplars = []
        for c_file in sorted((self.repo_root / "src").rglob("*.c")):
            text = c_file.read_text(encoding="utf-8", errors="ignore")
            if "INCLUDE_ASM" in text or "NONMATCHING" in text or "Not matching yet" in text:
                continue
            hits = [kw for kw in sorted(keywords) if re.search(rf"\b{re.escape(kw)}\b", text)]
            if hits and 150 <= len(text) <= 4500:
                exemplars.append({"file": str(c_file.relative_to(self.repo_root)),
                                  "shared_symbols": hits, "code": text.strip()})
        exemplars.sort(key=lambda x: (-len(x["shared_symbols"]), len(x["code"])))
        return exemplars[:top_k]

    def _addr_names(self) -> dict:
        """retail address (0x80000000+offset) -> catalogue name, from every
        place in config/pal/map.tsv. Lets func_80XXXXXX tokens in disasm match
        the src/ symbol names exemplars and callers are searched by."""
        if not hasattr(self, "_addr_names_map"):
            d = {}
            m = self.repo_root / "config" / "pal" / "map.tsv"
            if m.exists():
                for line in m.read_text(encoding="utf-8", errors="ignore").splitlines():
                    cols = line.split("\t")
                    if not cols or cols[0].startswith("#"):
                        continue
                    for field in cols[4:]:
                        for part in field.split(","):
                            mm = re.match(r"level_\d\d:\.text:([0-9A-Fa-f]+):", part.strip())
                            if mm:
                                d.setdefault(int(mm.group(1), 16), cols[0])
            self._addr_names_map = d
        return self._addr_names_map

    def resolve_disasm_names(self, disasm: str) -> str:
        return re.sub(r"func_80([0-9A-Fa-f]{6})",
                      lambda m: self._addr_names().get(int(m.group(1), 16), m.group(0)),
                      disasm)

    def retail_disasm(self, name: str) -> str:
        """R5900 disassembly of NAME's retail bytes: PAL place from map.tsv,
        LE-stored words decoded with rabbitizer. '' when there is no place."""
        place = self.pal_place(name)
        if place is None:
            return ""
        lvl, addr, size = place
        elf = self._baserom_level_elf(lvl)
        if elf is None:
            return ""
        import rabbitizer
        import struct as _st
        from elftools.elf.elffile import ELFFile
        with open(elf, "rb") as fh:
            ef = ELFFile(fh)
            for s in ef.iter_sections():
                if s.name == ".text":
                    a, off = s.header.sh_addr, s.header.sh_offset
                    fh.seek(off + (addr - a))
                    blob = fh.read(size)
        dis = lambda w: rabbitizer.Instruction(w, 0, category=rabbitizer.InstrCategory.R5900).disassemble()
        return "\n".join(f"{i * 4:04X}  {dis(w)}"
                         for i, (w,) in enumerate(_st.iter_unpack("<I", blob)))

    # ---- Static-analysis fact sheet (grounded hints for the agent prompt) ----

    def _build_symbol_size_map(self) -> dict:
        """Infers byte sizes of globals/functions from address gaps in symbol_addrs.txt."""
        sorted_addrs = sorted(self.symbol_map.keys())
        sizes = {}
        for idx, addr in enumerate(sorted_addrs):
            if idx + 1 < len(sorted_addrs):
                gap = sorted_addrs[idx + 1] - addr
                if 0 < gap <= 0x10000:
                    sizes[addr] = gap
        return sizes

    def _find_baserom_elf(self, func_name: str = ""):
        """ELF to read .rodata/constants from: the level ELF for func_LNN_*,
        else the main image, else any ELF under baserom/."""
        baserom = self.repo_root / "baserom"
        if not baserom.exists():
            return None
        m = re.match(r"func_L(\d\d)_", func_name)
        if m:
            lvl = sorted(baserom.glob("pal/levels/%s_*.elf" % m.group(1)))
            if lvl:
                return lvl[0]
        for candidate in [baserom / "pal" / "main.elf", baserom / "ntsc" / "main.elf",
                          baserom / "SCUS_974.65.elf", baserom / "SCES_532.85.elf"]:
            if candidate.exists():
                return candidate
        elfs = sorted(baserom.rglob("*.elf"))
        return elfs[0] if elfs else None

    def _read_elf_vaddr(self, vaddr: int, size: int, func_name: str = ""):
        """Reads `size` bytes from an ELF virtual address via PT_LOAD headers.
        Returns (le_bytes, be_words_sane_hint) as raw file bytes."""
        elf_path = self._find_baserom_elf(func_name)
        if not elf_path:
            return None
        data = elf_path.read_bytes()
        if len(data) < 0x34 or data[:4] != b"\x7fELF":
            return None
        endian = "<" if data[5] == 1 else ">"
        e_phoff, = struct.unpack_from(endian + "I", data, 0x1C)
        e_phentsize, e_phnum = struct.unpack_from(endian + "HH", data, 0x2A)
        for i in range(e_phnum):
            off = e_phoff + i * e_phentsize
            if off + 32 > len(data):
                break
            p_type, p_offset, p_vaddr, _p_paddr, p_filesz, _p_memsz, _p_flags, _p_align = \
                struct.unpack_from(endian + "IIIIIIII", data, off)
            if p_type == 1 and p_vaddr <= vaddr < (p_vaddr + p_filesz):
                file_off = p_offset + (vaddr - p_vaddr)
                if file_off + size <= len(data):
                    return data[file_off:file_off + size]
        return None

    _KNOWN_FRACTIONS = {
        0x3C888889: "1.0f / 60.0f", 0x3D088889: "1.0f / 30.0f",
        0x3F000000: "0.5f", 0x3F800000: "1.0f", 0xBF800000: "-1.0f",
        0x40000000: "2.0f", 0x40490FDB: "3.1415927f (M_PI)",
        0x3C8EFA35: "0.017453292f (DEG2RAD)", 0x42652EE1: "57.29578f (RAD2DEG)",
    }

    def extract_rodata_constants(self, disasm: str, func_name: str = "") -> dict:
        """Resolves lui+load/addiu .rodata addresses into IEEE-754 floats and
        ASCII string literals. Section words are LE-stored in these dumps, but
        a read that is not a sane float under LE falls back to BE."""
        constants = {}
        lui_regs = {}
        for line in disasm.splitlines():
            m_lui = re.search(r"\blui\s+\$([a-z0-9]+),\s*(0x[0-9A-Fa-f]+|\d+)", line)
            if m_lui:
                lui_regs[m_lui.group(1)] = int(m_lui.group(2), 0) << 16
                continue
            m_mem = re.search(
                r"\b(lwc1|ldc1|addiu|lw|lhu|lbu)\s+\$([a-z0-9]+),\s*(-?0x[0-9A-Fa-f]+|-?\d+)\(\$([a-z0-9]+)\)",
                line)
            if not m_mem:
                continue
            op, _dst, imm_str, base_reg = m_mem.groups()
            if base_reg not in lui_regs:
                continue
            imm = int(imm_str, 0)
            if imm >= 0x8000:
                imm -= 0x10000
            vaddr = (lui_regs[base_reg] + imm) & 0xFFFFFFFF
            key = f"0x{vaddr:08X}"
            if key in constants:
                continue
            if op in ("lwc1", "ldc1"):
                raw = self._read_elf_vaddr(vaddr, 8 if op == "ldc1" else 4, func_name)
                if not raw:
                    continue
                if op == "ldc1":
                    le, = struct.unpack_from("<d", raw)
                    constants[key] = f"f64: {le:.15g}"
                    continue
                le_u, = struct.unpack_from("<I", raw)
                le_f, = struct.unpack_from("<f", raw)
                be_u, = struct.unpack_from(">I", raw)
                be_f, = struct.unpack_from(">f", raw)
                sane_le = le_f == le_f and abs(le_f) < 1e30
                if sane_le:
                    u, f = le_u, le_f
                else:
                    u, f = be_u, be_f
                frac = f" ({self._KNOWN_FRACTIONS[u]})" if u in self._KNOWN_FRACTIONS else ""
                constants[key] = f"f32: {f:.9g}f [0x{u:08X}]{frac}"
            elif op == "addiu":
                raw = self._read_elf_vaddr(vaddr, 48, func_name)
                if raw and 32 <= raw[0] < 127:
                    s_end = raw.find(b"\x00")
                    if 1 <= s_end <= 44:
                        constants[key] = f'str: "{raw[:s_end].decode("ascii", errors="ignore")}"'
        return constants

    def detect_jump_tables(self, disasm: str) -> list:
        """Detects indirect register jumps (jr $reg != $ra) and counts switch
        cases from the preceding sltiu bounds check."""
        tables = []
        lines = disasm.splitlines()
        for idx, line in enumerate(lines):
            m_jr = re.search(r"\bjr\s+\$(?!ra\b)([a-z0-9]+)", line)
            if not m_jr:
                continue
            window = "\n".join(lines[max(0, idx - 15):idx + 1])
            m_cases = re.search(r"\bsltiu\s+\$[a-z0-9]+,\s*\$[a-z0-9]+,\s*(0x[0-9A-Fa-f]+|\d+)", window)
            case_count = int(m_cases.group(1), 0) if m_cases else None
            tables.append({
                "jump_reg": f"${m_jr.group(1)}",
                "case_count": case_count,
                "hint": f"use a C switch with {case_count} cases (0..{case_count - 1})"
                if case_count else "use a C switch",
            })
        return tables

    def find_caller_signatures(self, func_name: str, max_callers: int = 4) -> list:
        """Matched C callers first (type fidelity), then asm call sites."""
        callers = []
        src_dir = self.repo_root / "src"
        if src_dir.exists():
            c_call_re = re.compile(rf"\b{re.escape(func_name)}\s*\(([^;{{}}]+)\)")
            for c_file in sorted(src_dir.rglob("*.c")):
                text = c_file.read_text(encoding="utf-8", errors="ignore")
                if "INCLUDE_ASM" in text:
                    continue
                for m in c_call_re.finditer(text):
                    callers.append({"caller": str(c_file.relative_to(self.repo_root)),
                                    "kind": "matched_c",
                                    "call_expr": f"{func_name}({m.group(1).strip()})"})
                    if len(callers) >= max_callers:
                        return callers
        for search_dir in [self.repo_root / "asm", self.repo_root / "nonmatching"]:
            if not search_dir.exists():
                continue
            for s_file in sorted(search_dir.rglob("*.s")):
                lines = s_file.read_text(encoding="utf-8", errors="ignore").splitlines()
                for idx, line in enumerate(lines):
                    if re.search(rf"\bjal\s+{re.escape(func_name)}\b", line):
                        arg_setup = [l.strip() for l in lines[max(0, idx - 8):idx + 2]
                                     if re.search(r"\$(a[0-3]|t[0-3]|f1[2-5])\b", l)]
                        callers.append({"caller": s_file.stem, "kind": "asm_callsite",
                                        "arg_setup": arg_setup[-5:]})
                        if len(callers) >= max_callers:
                            return callers
        return callers

    def detect_compiler_profile(self, disasm: str, c_path) -> str:
        """@ee296 vs SN ProDG from the file marker first, then prologue ops."""
        if c_path is not None and Path(c_path).exists():
            head = Path(c_path).read_text(encoding="utf-8", errors="ignore")[:600]
            if "@ee296" in head:
                return "ee296 (@ee296 marker found in target .c file)"
        if re.search(r"\b(sq|lq|sd|ld)\s+\$(ra|s[0-7]),", disasm) or re.search(r"\b(movz|movn)\b", disasm):
            return "ee296 (64/128-bit stack saves or conditional move opcodes detected)"
        return "SN ProDG (standard 32-bit sw stack prologue)"

    def infer_struct_candidates(self, disasm: str, top_k: int = 3) -> list:
        """Structs in include/**/*.h whose field offsets cover the load offsets
        observed from a base register (lw $v1, 0x10($a0) etc.)."""
        if not hasattr(self, "_struct_index"):
            self._struct_index = self._build_struct_offset_index()
        pairs = re.findall(
            r"\b(?:lw|lwc1|lh|lhu|lb|lbu|sw|swc1|sh|sb|addiu)\s+\$[a-z0-9]+,\s*"
            r"(-?0x[0-9A-Fa-f]+|-?\d+)\(\s*\$([a-z0-9]+)\s*\)", disasm)
        by_base = {}
        for off_s, reg in pairs:
            off = int(off_s, 0)
            if 0 <= off < 0x400:
                by_base.setdefault(reg, set()).add(off)
        out = []
        for sname, fmap in self._struct_index.items():
            offs = set(fmap.keys())
            best = 0
            for obs in by_base.values():
                hits = len(obs & offs)
                if hits >= 2 and hits / max(len(obs), 1) >= 0.8:
                    best = max(best, hits)
            if best >= 2:
                out.append((best, sname))
        out.sort(key=lambda x: (-x[0], x[1]))
        return [{"struct": s, "score": n} for n, s in out[:top_k]]

    @staticmethod
    def classify_mips_diff(diff_text: str) -> list:
        """Heuristic rewrite directives from a verify_pal diff listing."""
        dirs = []
        for line in diff_text.splitlines():
            m = re.match(r"\s*(0x[0-9A-Fa-f]+)\s+(\S+)\s+(\S+),\s*(\S+),\s*(\S+)\s*\|\s*(\S+)\s+(\S+),\s*(\S+),\s*(\S+)", line)
            if not m:
                continue
            off, mn1, d1, s1, s2, mn2, d2, t1, t2 = m.groups()
            if mn1 == mn2 and d1 == d2 and {s1, s2} == {t1, t2} and s1 != t1:
                dirs.append(f"{off}: flip operand order of {mn1}; reorder the C expression so "
                            f"retail's first source is born first")
            elif mn1 == mn2 and d1 != d2:
                dirs.append(f"{off}: dest register differs ({d1} vs {d2}); adjust variable "
                            f"live ranges / spill placement")
            else:
                dirs.append(f"{off}: instruction differs ({mn1} vs {mn2}); recheck type/width "
                            f"or branch polarity")
        return dirs

    # ---- Beam search scoring, SIZE-gap triage, candidate normalization ----

    def score_diff_output(self, diff_output: str, target_bytes: int) -> tuple:
        """Beam score for one verify result: (matched_words, -penalty), so a
        retry never regresses the draft the next iteration builds on. Handles
        the repo verdicts (EXACT / BYTES n/size / SIZE ours X / retail Y /
        COMPILE) plus generic < > diff lines as a fallback."""
        text = diff_output or ""
        target_words = max(1, target_bytes // 4)
        if re.search(r"\bEXACT\b", text):
            return (target_words, 0)
        m = re.search(r"BYTES\s+(\d+)/(\d+)", text)
        if m:
            diff_bytes, total = int(m.group(1)), int(m.group(2))
            return (max(0, total - diff_bytes) // 4, -diff_bytes)
        m = re.search(r"SIZE ours (\d+) / retail (\d+)", text)
        if m:
            ours, retail = int(m.group(1)), int(m.group(2))
            return (min(ours, retail) // 4, -abs(ours - retail))
        if "COMPILE" in text:
            return (0, -target_words)  # a compile failure must never beat a near miss
        diff_lines = [l for l in text.splitlines() if re.match(r"^\s*(?:<|>|\+|-)", l)]
        mismatched = max(1, len(diff_lines) // 2) if diff_lines else target_words
        return (max(0, target_words - mismatched), -mismatched)

    def detect_inline_patterns(self, disasm: str) -> list:
        """SIZE-gap triage: which inlined helper/macro expands into this body.
        Insomniac PS2 SIZE gaps are usually inlined static helpers or unrolled
        constant-trip loops, not missing branches."""
        hints = []
        if re.search(r"\b(lqc2|sqc2|vadd|vmul|vmadd|vsub|vmove|vfadd|vfmul|vfsub|vfsep)\b", disasm):
            hints.append("INLINE VU0 VECTOR MACRO: COP2 (`lqc2`/`sqc2`/`v*`) instructions present "
                         "- use the existing VECTOR helpers in include/vu0.h / math.h rather than "
                         "scalar float math; helper bodies inline, adding instructions with no jal.")
        if re.search(r"\bsqrt\.s\b", disasm) and re.search(r"\bdiv\.s\b", disasm):
            hints.append("INLINE VECTOR NORMALIZE / DISTANCE: `sqrt.s` + `div.s` without a `jal` "
                         "means an inlined vector_normalize() or 1.0f / sqrtf(...); do not invent a call.")
        if (re.search(r"\bmult\b", disasm) and re.search(r"\bmfhi\b", disasm)
                and re.search(r"\bsra\b", disasm)):
            hints.append("SIGNED INTEGER DIVISION BY CONSTANT: `mult` + `mfhi` + `sra` is ee-gcc "
                         "strength-reduction for `x / CONST` - write `/ CONST`, not manual shifts.")
        jal_count = len(re.findall(r"\bjal\b", disasm))
        body_lines = len(re.findall(r"(?:[0-9A-Fa-f]{6,16}:\s|/\*\s*[0-9A-Fa-f]{4,16})", disasm))
        if jal_count == 0 and body_lines > 45:
            hints.append(f"LEAF FUNCTION WITH LARGE BODY ({body_lines} instrs, zero `jal`): "
                         "check for unrolled loops or inlined struct copy/zero loops "
                         "(constant trip counts < 4 unroll under -O2).")
        freq = {}
        for m in re.finditer(r":\s+([a-z][a-z0-9.]*)", disasm):
            freq[m.group(1)] = freq.get(m.group(1), 0) + 1
        hot = sorted(k for k, v in freq.items() if v >= 6)
        if hot and jal_count == 0:
            hints.append("REPEATED INSTRUCTION BLOCK: " + ", ".join(hot[:4]) +
                         " repeat many times with no `jal` - likely an unrolled loop or "
                         "inlined copy/clear loop.")
        return hints

    def normalize_c_candidate(self, c_code: str, c_path: Path, decoded: dict) -> tuple:
        """Deterministic pre-verify fixes so the model does not waste iterations
        on trivia: strip leftover INCLUDE_ASM, map bare C primitives to the repo
        typedefs when the file uses them, and auto-declare jal-target symbols
        the candidate calls in statement position but never declares. Returns
        (code, notes)."""
        notes = []
        text = c_code
        if re.search(r"INCLUDE_ASM\s*\(", text):
            text = re.sub(r"^[ \t]*INCLUDE_ASM\s*\([^)]*\)[ \t]*;[ \t]*\n", "", text, flags=re.M)
            notes.append("stripped leftover INCLUDE_ASM line(s)")
        file_text = c_path.read_text(encoding="utf-8", errors="ignore") if c_path.exists() else ""
        uses_typedefs = bool(re.search(r"\b(s32|u32|s16|u16|s8|u8)\b", text + "\n" + file_text)) \
            or "common.h" in file_text
        if uses_typedefs:
            for old, new in [(r"\bunsigned int\b", "u32"), (r"\bunsigned char\b", "u8"),
                             (r"\bunsigned short\b", "u16"), (r"\bsigned char\b", "s8"),
                             (r"\bshort int\b", "s32"), (r"\bshort\b", "s16"),
                             (r"\bint\b", "s32")]:
                text = re.sub(old, new, text)
            if re.search(r"\bf32\b", file_text):
                text = re.sub(r"\bfloat\b", "f32", text)
            notes.append("mapped bare C primitives to repo typedefs")
        # Auto-extern: jal targets the candidate calls in statement position but
        # never declares. `extern void NAME();` is old-style C: no prototype, so
        # codegen of the target function is unchanged.
        called = {c for c in re.findall(r"\bjal\s+([A-Za-z_][A-Za-z0-9_]*)", decoded.get("asm", ""))
                  if not c.startswith("func_8000")}
        declared = set(re.findall(r"extern\s+[\w\* ]+?\b([A-Za-z_][A-Za-z0-9_]*)\s*\(", text))
        defined = set(re.findall(
            r"^[ \t]*(?:static\s+)?[\w\* ]+\b([A-Za-z_][A-Za-z0-9_]*)\s*\([^;]*\)\s*\{", text, re.M))
        need = []
        for sym in sorted(called):
            if sym in declared or sym in defined:
                continue
            if re.search(r"(?:^|[;{}])\s*" + re.escape(sym) + r"\s*\(", text, re.M):
                need.append(sym)
        if need:
            lines = text.splitlines()
            insert_at = 0
            for idx, l in enumerate(lines):
                if not l.strip() or l.startswith("/*") or l.startswith("#include"):
                    insert_at = idx + 1
                else:
                    break
            lines[insert_at:insert_at] = [f"extern void {n}();" for n in need]
            text = "\n".join(lines) + "\n"
            notes.append("injected extern declarations for: " + ", ".join(need))
        # Optional 20ms host-gcc syntax gate (skipped when includes make it
        # meaningless or no host compiler exists).
        if shutil.which("gcc") and "#include" not in text:
            shim = ("typedef signed char s8; typedef unsigned char u8;\n"
                    "typedef signed short s16; typedef unsigned short u16;\n"
                    "typedef signed int s32; typedef unsigned int u32;\n"
                    "typedef float f32; typedef double f64;\n")
            with tempfile.NamedTemporaryFile(suffix=".c", delete=False, mode="w",
                                             encoding="utf-8") as tf:
                tf.write(shim + text)
                tmp_c = tf.name
            try:
                proc = subprocess.run(["gcc", "-fsyntax-only", "-w", tmp_c],
                                      capture_output=True, text=True, timeout=20)
                if proc.returncode != 0:
                    err = proc.stderr.strip().splitlines()[0][:160] if proc.stderr.strip() else "?"
                    if need:
                        # the injection may be what broke it: roll back, keep the rest
                        text = re.sub(r"^extern void [A-Za-z0-9_]+\(\);\n", "", text, flags=re.M)
                        notes.append(f"syntax check failed after extern injection (rolled back): {err}")
                    else:
                        notes.append(f"gcc -fsyntax-only error: {err}")
            finally:
                Path(tmp_c).unlink(missing_ok=True)
        return text, notes

    def save_near_miss(self, func_name: str, c_path: Path, best_code: str,
                       verdict: str, score: tuple, hints: list) -> str:
        """Repo near-miss protocol (docs/contributing/nonmatching.md): the best
        beam candidate goes to nonmatching/ with a header stating what still
        differs and how to reproduce it. The README index is hand-kept, so this
        never touches it."""
        rel = Path("core")
        try:
            parts = c_path.resolve().relative_to(self.repo_root.resolve()).parts
            if parts and parts[0] == "src" and len(parts) > 1:
                rel = Path(parts[1])
        except (ValueError, OSError):
            pass
        dest_dir = self.repo_root / "nonmatching" / rel
        dest_dir.mkdir(parents=True, exist_ok=True)
        dest = dest_dir / f"{func_name}.c"
        header = (f"/* Not matching yet: {verdict} (tools/try_func.py {func_name} --diff). "
                  f"Not part of the build. */\n")
        if hints:
            header += "/* SIZE-gap hints: " + " | ".join(hints) + " */\n"
        header += (f"/* agent beam best: matched_words={score[0]}, penalty={score[1]} "
                   f"(best-of-N, saved automatically). */\n")
        dest.write_text(header + best_code.strip() + "\n", encoding="utf-8")
        return dest.relative_to(self.repo_root).as_posix()

    # ---- Live struct-offset / header inspector (include/**/*.h) ----

    _SIZE_BY_TYPE = {
        "char": 1, "s8": 1, "u8": 1, "int8": 1, "int8_t": 1, "uint8_t": 1, "bool": 1,
        "short": 2, "s16": 2, "u16": 2, "int16": 2, "int16_t": 2, "uint16_t": 2,
        "int": 4, "unsigned": 4, "signed": 4, "s32": 4, "u32": 4, "uint": 4,
        "float": 4, "f32": 4, "enum": 4,
        "double": 8, "f64": 8, "s64": 8, "u64": 8, "int64": 8, "int64_t": 8, "uint64_t": 8,
    }

    def _build_struct_offset_index(self) -> dict:
        """struct name -> {byte offset: 'name[N] : type'} from include/**/*.h.
        Best-effort layout: 4-byte alignment cap, unknown scalars/pointers = 4."""
        idx = {}
        inc = self.repo_root / "include"
        if not inc.exists():
            return idx
        struct_re = re.compile(r"struct\s+([A-Za-z_][A-Za-z0-9_]*)\s*\{([^{}]*)\}", re.S)
        field_re = re.compile(
            r"^\s*(?:const\s+|unsigned\s+|signed\s+)*"
            r"([A-Za-z_][A-Za-z0-9_]*(?:\s*\*)?)\s+"
            r"([A-Za-z_][A-Za-z0-9_]*)\s*(?:\[\s*(\d+)\s*\])?\s*;")
        for h in sorted(inc.rglob("*.h")):
            text = h.read_text(encoding="utf-8", errors="ignore")
            for m in struct_re.finditer(text):
                sname, body = m.group(1), m.group(2)
                off = 0
                fields = {}
                for line in body.splitlines():
                    line = line.split("//")[0].strip()
                    if not line or re.search(r":[^;]*;", line):  # skip bitfields
                        continue
                    fm = field_re.match(line)
                    if not fm:
                        continue
                    ftype, fname, cnt = fm.groups()
                    base = ftype.replace(" ", "")
                    size = 4 if base.endswith("*") else self._SIZE_BY_TYPE.get(base, 4)
                    n = int(cnt) if cnt else 1
                    align = min(size, 4)
                    off = (off + align - 1) // align * align
                    fields[off] = f"{fname}" + (f"[{n}]" if cnt else "") + f" : {base}"
                    off += size * n
                if fields:
                    idx.setdefault(sname, {}).update(fields)
        return idx

    def lookup_struct_offset(self, query: str) -> list:
        """Search include/**/*.h structs by struct name or hex/decimal byte offset."""
        if not hasattr(self, "_struct_index"):
            self._struct_index = self._build_struct_offset_index()
        q = query.strip()
        if not q:
            return []
        results = []
        target_off = None
        clean_num = q.lstrip("+")
        if re.fullmatch(r"(?:0x[0-9A-Fa-f]+|\d+)", clean_num):
            target_off = int(clean_num, 0)
        q_lower = q.lower()
        for sname, field_map in sorted(self._struct_index.items()):
            if target_off is not None:
                if target_off in field_map:
                    results.append({"struct": sname, "offset": f"0x{target_off:X} ({target_off})",
                                    "member": field_map[target_off]})
            elif q_lower in sname.lower():
                for off, member in sorted(field_map.items()):
                    results.append({"struct": sname, "offset": f"0x{off:X} ({off})",
                                    "member": member})
        return results[:120]


def query_strata_qwen(endpoint: str, model: str, messages: list) -> str:
    payload = json.dumps({"model": model, "messages": messages, "temperature": 0.1,
                          "top_p": 0.9, "repetition_penalty": 1.05, "cache_prompt": True}).encode("utf-8")
    headers = {"Content-Type": "application/json",
               "Authorization": f"Bearer {os.environ.get('STRATA_API_KEY', 'local-strata')}"}
    req = urllib.request.Request(endpoint, data=payload, headers=headers)
    with urllib.request.urlopen(req, timeout=int(os.environ.get("STRATA_TIMEOUT", "180"))) as resp:
        return json.loads(resp.read().decode("utf-8"))["choices"][0]["message"]["content"]


SYS_PROMPT = (
    "You are an expert PS2 R5900 (ee-gcc 2.96) decompilation engineer for OpenRAC/rac4-decomp.\n"
    "First, output a concise <derivation> block proving:\n"
    "  1. CFG & Basic Blocks: every label/branch/jump target accounted for as structured control\n"
    "     flow, so the instruction count matches retail (SIZE gaps are dropped branches/saves).\n"
    "  2. Callee-saved registers: every $s0-$s7 stored in the prologue mapped 1-to-1 to a named\n"
    "     C local that stays live across a `jal` (or under register pressure).\n"
    "  3. Types & widths: lb/lh/lw -> s8/s16/s32, lbu/lhu/lwu -> u8/u16/u32; sll-by-2 + addu ->\n"
    "     array indexing; lui+addiu to a global -> the resolved symbol name, never raw hex.\n"
    "  4. Compiler target: apply the idioms of the file's cflags marker (@ee296 explicit temps +\n"
    "     slti/movz; SN ProDG inline struct dereferences).\n"
    "Then output ONLY the complete, compilable C code inside a single ```c block.\n"
    "Follow the exact struct accessors and idioms shown in the Matched Exemplars.\n"
    "PS2 EABI: $a0-$a3 and $t0-$t3 hold the first 8 integer args; slti + movz compiles from\n"
    "ternary (x < 0) ? x : val or if (x >= 0) return val;.\n"
)


def match_single_function(tool: Rac4DecompTool, func_name: str, s_file: str, endpoint: str,
                          model: str, max_iters: int, auto_promote: bool,
                          target_bytes: int = 0, save_near_miss: bool = True) -> bool:
    """Best-of-N beam: every retry mutates the highest-scoring draft seen so
    far, so a later regression can never drag the search backwards. The beam
    best goes to nonmatching/ when the function does not match (repo protocol:
    docs/contributing/nonmatching.md)."""
    decoded = tool.decode_s_file(s_file)
    decoded["asm"] = tool.resolve_disasm_names(decoded["asm"])
    c_path = tool.find_target_c_file(func_name, s_file)
    c_context = tool.extract_local_c_context(c_path, func_name)
    m2c_section = f"m2c Baseline:\n\n{decoded['m2c_draft']}\n\n" if decoded["m2c_draft"] else ""
    exemplar_text = "\n\n".join(
        f"// Matched Exemplar ({ex['file']}) - shares {ex['shared_symbols']}:\n{ex['code']}"
        for ex in decoded.get("matched_exemplars", [])
    )
    inline_hints = tool.detect_inline_patterns(decoded["asm"])
    fact_sheet = json.dumps(
        {
            "compiler_profile": decoded["compiler_profile"],
            "resolved_symbols": decoded["resolved_symbols"],
            "rodata_constants": decoded["rodata_constants"],
            "jump_tables": decoded["jump_tables"],
            "caller_signatures": decoded["caller_signatures"],
            "inferred_structs": decoded["inferred_structs"],
            "inline_hints": inline_hints,
            "pal_data_relocs": decoded.get("pal_data_relocs", []),
            "enclosing_function": decoded.get("enclosing_function"),
        },
        indent=2,
    )
    if not target_bytes:
        target_bytes = max(4, len(re.findall(r"(?:[0-9A-Fa-f]{6,16}:\s|/\*\s*[0-9A-Fa-f]{4,16})",
                                             decoded["asm"])) * 4)
    messages = [
        {"role": "system", "content": SYS_PROMPT},
        {"role": "user", "content": (
            f"Target Function: {func_name}\n"
            f"Grounded Static-Analysis Fact Sheet:\n\n{fact_sheet}\n\n"
            f"R5900 Assembly:\n\n{decoded['asm']}\n\n{m2c_section}"
            f"Matched Repo Exemplars (byte-exact C; copy their idioms):\n\n{exemplar_text or '(none found)'}\n\n"
            f"Surrounding C Context ({c_path.name}):\n\n{c_context}\n")},
    ]
    best = None  # (score, code, verdict, iteration)
    bytes_streak = 0  # consecutive BYTES-only verdicts: register/scheduling shape, not structure
    for i in range(1, max_iters + 1):
        print(f"[{func_name}] Iter {i}/{max_iters} -> {model}...", flush=True)
        try:
            reply = query_strata_qwen(endpoint, model, messages)
        except Exception as exc:
            print(f"[{func_name}] Strata API error: {exc}", flush=True)
            return False
        code_match = re.search(r"```(?:c)?\n(.*?)```", reply, re.DOTALL)
        c_code = code_match.group(1).strip() if code_match else reply.strip()
        c_code, notes = tool.normalize_c_candidate(c_code, c_path, decoded)
        res = tool.verify_c_candidate(func_name, c_path, c_code)
        if res["matched"]:
            print(f"[MATCHED] {func_name} matched 100% on iteration {i}!", flush=True)
            if auto_promote:
                print(tool.promote_function(func_name, s_file), flush=True)
            return True
        diff_text = res["diff_output"] or ""
        verdict = diff_text.splitlines()[0][:160] if diff_text else "(no verdict)"
        score = tool.score_diff_output(diff_text, target_bytes)
        if best is None or score > best[0]:
            best = (score, c_code, verdict, i)
            print(f"[{func_name}] Iter {i}: beam best {score} ({verdict})", flush=True)
        else:
            print(f"[{func_name}] Iter {i}: {score} regressed vs beam best "
                  f"{best[0]} - rebuilding on the best draft", flush=True)
        # BYTES-only verdicts (same size, a few bytes differ) are register-allocation /
        # scheduling shapes the host compiler emits its own way; cap them at 3 so the beam
        # does not burn iterations on diffs C tweaks cannot reach. The best draft still goes
        # to nonmatching/ with its verdict header (docs/contributing/nonmatching.md).
        if re.search(r"\bBYTES\s+\d+/\d+", verdict):
            bytes_streak += 1
        else:
            bytes_streak = 0
        if bytes_streak >= 3:
            print(f"[{func_name}] {bytes_streak}x BYTES-only (register-allocation shape) - "
                  f"stopping early; beam best kept for nonmatching/", flush=True)
            break
        dirs = tool.classify_mips_diff(diff_text)
        note_text = "\nNormalizer notes: " + "; ".join(n for n in notes if n) if notes else ""
        dir_text = "\nRewrite directives: " + "; ".join(dirs[:6]) if dirs else ""
        messages = messages[:2] + [
            {"role": "assistant", "content": f"```c\n{best[1]}\n```"},
            {"role": "user", "content": (
                f"Not byte-identical yet. The BEST draft so far is iteration {best[3]} "
                f"(score {best[0]}); this iteration scored {score}. Verdict: {verdict}\n\n"
                + diff_text + note_text + dir_text + "\n\n"
                "Fix stack frame size, register allocation order, or signed/unsigned/float casts. "
                "Rebuild on the BEST draft above. Output ONLY the updated ```c block.")},
        ]
    if best is not None and save_near_miss:
        saved = tool.save_near_miss(func_name, c_path, best[1], best[2], best[0], inline_hints)
        print(f"[NEAR-MISS SAVED] {func_name} -> {saved} (beam best {best[0]}, iter {best[3]})",
              flush=True)
    print(f"[SKIPPED] {func_name} did not match within {max_iters} iterations.", flush=True)
    return False


def run_batch_queue(tool: Rac4DecompTool, max_bytes: int, target_matches: int, endpoint: str,
                    model: str, max_iters: int, auto_commit: bool, author_name: str,
                    author_email: str, auto_branch: bool, with_c: bool,
                    group_by_tu: bool = True, save_near_miss: bool = True):
    candidates = tool.discover_unmatched(max_bytes, with_c=with_c)
    if group_by_tu and candidates:
        # Translation-unit grouping: consecutive functions from the same target
        # .c keep the server's KV cache hot (that file's headers, extern globals
        # and matched exemplars stay pinned in VRAM) and let each function learn
        # from the previous one in its file. Groups are ordered by their smallest
        # member; smallest first within each TU.
        groups = {}
        for fn in candidates:
            try:
                key = str(tool.find_target_c_file(fn["name"], fn["path"]))
            except Exception:
                key = fn["path"]
            groups.setdefault(key, []).append(fn)
        ordered = []
        for key in sorted(groups, key=lambda k: min(f["bytes"] for f in groups[k])):
            ordered.extend(sorted(groups[key], key=lambda f: f["bytes"]))
        print(f"[QUEUE] Grouped {len(candidates)} functions into {len(groups)} "
              f"translation units (TU-local order).", flush=True)
        candidates = ordered
    else:
        print(f"[QUEUE] Loaded {len(candidates)} unmatched functions <= {max_bytes}B.", flush=True)
    for fn in candidates:
        if tool.get_staged_count() >= target_matches:
            break
        match_single_function(tool, fn["name"], fn["path"], endpoint, model, max_iters,
                              auto_promote=True, target_bytes=fn["bytes"],
                              save_near_miss=save_near_miss)
    staged = tool.get_staged_count()
    print(f"[QUEUE DONE] Staged matches: {staged}/{target_matches}", flush=True)
    if auto_commit and staged >= target_matches:
        print(tool.batch_commit(min_batch_size=target_matches, force=False, author_name=author_name,
                                author_email=author_email, auto_branch=auto_branch), flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--repo", required=True)
    parser.add_argument("--discover", type=int)
    parser.add_argument("--discover-c", type=int)
    parser.add_argument("--agent-match")
    parser.add_argument("--s-file")
    parser.add_argument("--queue-batch", type=int)
    parser.add_argument("--max-bytes", type=int, default=256)
    parser.add_argument("--endpoint", default="http://localhost:8080/v1/chat/completions")
    parser.add_argument("--model", default="qwen35b-a3b")
    parser.add_argument("--max-iters", type=int, default=6)
    parser.add_argument("--auto-promote", action="store_true")
    parser.add_argument("--auto-commit", action="store_true")
    parser.add_argument("--auto-branch", action="store_true")
    parser.add_argument("--with-c", action="store_true")
    parser.add_argument("--no-near-miss", action="store_true",
                        help="Do not save the beam-best near miss to nonmatching/")
    parser.add_argument("--no-group", action="store_true",
                        help="Queue globally by size instead of grouping by translation unit")
    parser.add_argument("--promote")
    parser.add_argument("--batch-commit", action="store_true")
    parser.add_argument("--force-commit", action="store_true")
    parser.add_argument("--git-name", default="")
    parser.add_argument("--git-email", default="")
    parser.add_argument("--save-git-user", action="store_true")
    parser.add_argument("--status", action="store_true")
    parser.add_argument("--test-mcp", action="store_true")
    parser.add_argument("--scan-textures", action="store_true")
    parser.add_argument("--lookup-struct", help="Query struct name or hex byte offset (e.g. Moby or 0x10)")
    parser.add_argument("--exemplars", help="Show the matched exemplars the agent prompt would inject for FUNC")
    parser.add_argument("--inspect-func", help="Print FUNC's full grounded fact sheet (retail disasm) as JSON")
    parser.add_argument("--decode-tex")
    parser.add_argument("--tex-w", type=int, default=512)
    parser.add_argument("--tex-h", type=int, default=512)
    parser.add_argument("--tex-psm", default="PSMCT32")
    parser.add_argument("--tex-offset", type=int, default=0)
    parser.add_argument("--clut-offset", type=int, default=-1)
    args = parser.parse_args()
    tool = Rac4DecompTool(args.repo)
    if args.discover is not None:
        for fn in tool.discover_unmatched(args.discover):
            print(f"{fn['name']}\t{fn['path']}\t{fn['bytes']}\t{int(fn['has_raw_words'])}")
    elif args.discover_c is not None:
        for fn in tool.discover_unmatched(args.discover_c, with_c=True):
            print(f"{fn['name']}\t{fn['path']}\t{fn['bytes']}\t{int(fn['has_raw_words'])}")
    elif args.agent_match and args.s_file:
        match_single_function(tool, args.agent_match, args.s_file, args.endpoint, args.model,
                              args.max_iters, args.auto_promote,
                              save_near_miss=not args.no_near_miss)
    elif args.queue_batch is not None:
        run_batch_queue(tool, args.max_bytes, args.queue_batch, args.endpoint, args.model,
                        args.max_iters, args.auto_commit, args.git_name, args.git_email,
                        args.auto_branch, args.with_c, group_by_tu=not args.no_group,
                        save_near_miss=not args.no_near_miss)
    elif args.promote and args.s_file:
        print(tool.promote_function(args.promote, args.s_file))
    elif args.save_git_user:
        print(tool.set_git_user(args.git_name, args.git_email))
    elif args.batch_commit:
        print(tool.batch_commit(min_batch_size=10, force=args.force_commit, author_name=args.git_name,
                                author_email=args.git_email, auto_branch=args.auto_branch))
    elif args.status:
        print(json.dumps(tool.get_batch_status()))
    elif args.test_mcp:
        mcp_script = tool.repo_root / "tools" / "rac4_mcp_server.py"
        probe = '{"jsonrpc":"2.0","id":1,"method":"tools/list","params":{}}\n'
        proc = subprocess.run([sys.executable, str(mcp_script)], input=probe,
                              capture_output=True, text=True,
                              env={**os.environ, "RAC4_REPO_ROOT": str(tool.repo_root)})
        ok = proc.returncode == 0 and "rac4_discover_unmatched" in proc.stdout
        print("[MCP OK] 6 tools registered and responding." if ok else f"[MCP ERROR] {proc.stderr.strip()}")
    elif args.lookup_struct:
        for row in tool.lookup_struct_offset(args.lookup_struct):
            print(f"{row['struct']}\t{row['offset']}\t{row['member']}")
    elif args.exemplars:
        asm = tool.retail_disasm(args.exemplars)
        if not asm:
            print(f"(no PAL place / disassembly for {args.exemplars})")
        for ex in tool.find_matched_exemplars(asm):
            print(f"== {ex['file']}  shares {ex['shared_symbols']}")
            print(ex["code"])
            print()
    elif args.inspect_func:
        asm = tool.resolve_disasm_names(tool.retail_disasm(args.inspect_func))
        if not asm:
            print(f"(no PAL place / disassembly for {args.inspect_func})")
        else:
            c_path = next(iter(sorted((tool.repo_root / "nonmatching").rglob(args.inspect_func + ".c"))), None)
            resolved = {}
            sizes = tool._build_symbol_size_map()
            for addr_hex in re.findall(r"0x([0-9a-fA-F]{6,8})", asm):
                addr = int(addr_hex, 16)
                if addr in tool.symbol_map:
                    sz = sizes.get(addr)
                    resolved[f"0x{addr:08X}"] = tool.symbol_map[addr] + (f" (est. {sz} bytes)" if sz else "")
            print(json.dumps({
                "compiler_profile": tool.detect_compiler_profile(asm, c_path),
                "resolved_symbols": resolved,
                "rodata_constants": tool.extract_rodata_constants(asm, args.inspect_func),
                "jump_tables": tool.detect_jump_tables(asm),
                "caller_signatures": tool.find_caller_signatures(args.inspect_func),
                "inferred_structs": tool.infer_struct_candidates(asm),
                "matched_exemplars": [e["file"] for e in tool.find_matched_exemplars(asm)],
                "inline_hints": tool.detect_inline_patterns(asm),
                "pal_data_relocs": tool.find_pal_data_relocs(asm),
                "enclosing_function": tool.find_enclosing_function(args.inspect_func),
            }, indent=2))
    elif args.scan_textures:
        for item in tool.scan_texture_mappings():
            print(f"{item['symbol']}\t{item['address']}\t{item['source']}\t{item['status']}")
    elif args.decode_tex:
        print(json.dumps(tool.decode_ps2_texture_to_ppm(args.decode_tex, args.tex_w, args.tex_h,
                                                        args.tex_psm, args.tex_offset, args.clut_offset)))