#!/usr/bin/env python3
"""Batch-10 port driver: works one half of build/batch10_split/ at a time.

Per function: claim -> stage p1.c from the PAL C -> ensure a root-catalogue row
(verified against both discs' bytes) -> try_func verdict -> land EXACT into
src/<area>/<addr>.c (src/pal copy kept) -> log -> update the half's tsv status.

Progress is logged to build/batch10_split/<half>_log.tsv and summarised in
BATCH10_PROGRESS.md. With --commit the landed C, the catalogue and the summary
are committed to this repo; --push additionally pushes this repo and the
rac4-workbench repo (where a copy of the summary + logs is kept).

Usage:
  venv/Scripts/python.exe tools/batch10_port.py --half ai_a --owner ai-a [--limit N]
                                                 [--commit] [--push] [--force]
Verdicts follow tools/try_func.py: EXACT lands; BYTES/SIZE/COMPILE are logged
as tried:<verdict> and left for a human pass; SIZE is never kept.
"""
from __future__ import annotations

import argparse
import datetime
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

# The Sony EE profiles run headless inside WSL; this host's distro is
# Ubuntu-22.04 (the scripts' docker-desktop default does not exist here).
os.environ.setdefault("EE296_WSL_DISTRO", "Ubuntu-22.04")
os.environ.setdefault("EE32_040921_WSL_DISTRO", "Ubuntu-22.04")

ROOT = Path(__file__).resolve().parent.parent
VENV_PY = ROOT / "venv" / ("Scripts/python.exe" if os.name == "nt" else "bin/python")
GIT_BASH = r"C:\Program Files\Git\bin\bash.exe" if os.name == "nt" else "bash"
sys.path.insert(0, str(ROOT / "tools"))
import try_func as tf  # noqa: E402  (compiled/compare; no bash resolution used)
SPLIT = ROOT / "build" / "batch10_split"
WORKBENCH = Path(r"C:\Users\irish\Desktop\strata-ai\rac4-workbench")
PLACE_RE = re.compile(
    r"^(main|frontbin|level_[0-9]{2}):([A-Za-z_.]+):([0-9A-Fa-f]+):(\d+)$")


def git(args, cwd=ROOT):
    return subprocess.run(["git"] + args, cwd=str(cwd), capture_output=True, text=True)


def load_rows(half):
    path = SPLIT / f"{half}.tsv"
    rows = []
    with open(path, encoding="utf-8") as f:
        for line in f:
            if line.startswith("#") or not line.strip():
                continue
            n, file, size, place, status = line.rstrip("\n").split("\t")
            rows.append([n, file, size, place, status])
    return rows, path


def save_rows(rows, path):
    with open(path, "w", encoding="utf-8") as f:
        f.write("# name\tsource_file\tsize\tplace\tstatus\n")
        for r in rows:
            f.write("\t".join(r) + "\n")


def catalogue_names():
    names = set()
    for rel in ("functions.tsv", "overlay_functions.tsv"):
        with open(ROOT / "config" / rel, encoding="utf-8") as f:
            for line in f:
                if not line.strip() or line.startswith("#"):
                    continue
                c = line.split("\t")
                # mirror layout.catalogue: overlay rows of class "main" are
                # matched under their resident name and stay out of the catalogue
                if rel == "overlay_functions.tsv" and len(c) > 3 and c[3] == "main":
                    continue
                names.add(c[0])
    return names


def elf_bytes(elf_rel, sec, addr, size):
    from elftools.elf.elffile import ELFFile
    path = Path(elf_rel)


def overlay_us_elf(lv):
    """private/overlays/levels/<directory>/overlay.elf for level id LV (L00)."""
    with open(ROOT / "config" / "overlays.tsv", encoding="utf-8") as f:
        for line in f:
            if line.startswith("#") or not line.strip():
                continue
            c = line.split("\t")
            if c[0] == lv:
                return ROOT / "private" / "overlays" / "levels" / c[1] / "overlay.elf"
    return None


def overlay_pal_elf(num):
    hits = sorted((ROOT / "baserom" / "pal" / "levels").glob(num + "_*.elf"))
    return hits[0] if hits else None


def primary_place(place):
    """Multi-place rows list every program a function lives in
    ("main:.text:A:S,frontbin:.text:B:S"); prefer the main place."""
    for part in place.split(","):
        if part.startswith("main:"):
            return part
    return place.split(",")[0]


def overlay_land_dir(num):
    pat = re.compile(r"^l" + num + "_", re.I)
    hits = sorted(d for d in (ROOT / "src" / "overlays").iterdir()
                  if d.is_dir() and pat.match(d.name))
    return hits[0] if hits else None
    with open(path, "rb") as f:
        e = ELFFile(f)
        for s in e.iter_sections():
            if s.name == sec:
                f.seek(s["sh_offset"] + (addr - s["sh_addr"]))
                return f.read(size)
    return None


def seg_for(sec):
    if sec == "core.text":
        return "core_text"
    if sec == "net.text":
        return "net_text"
    return "text"


def area_dir(seg):
    return {"core_text": "core", "net_text": "net"}.get(seg, "game")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--half", required=True, choices=["ai_a", "ai_b"])
    ap.add_argument("--owner", default="ai")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--commit", action="store_true")
    ap.add_argument("--push", action="store_true")
    ap.add_argument("--force", action="store_true", help="commit below the 10-function rule")
    ap.add_argument("--relabel", action="store_true",
                    help="requeue dropped:us-bytes-differ rows whose us/map place is '-' as staged")
    args = ap.parse_args()

    us_places = {}
    with open(ROOT / "config" / "us" / "map.tsv", encoding="utf-8") as f:
        for line in f:
            if not line.strip() or line.startswith("#"):
                continue
            c = line.split("\t")
            if len(c) > 4:
                us_places[c[0]] = c[4]

    # NOTE: no PATH surgery here. cc.sh/try_func need Git Bash, and rebuilding
    # or reordering PATH in-process makes MSYS mis-resolve the inner `bash`
    # (WSL stub / not-found). The launching shell must put
    # C:\Program Files\Git\bin on PATH instead.

    rows, tsv = load_rows(args.half)
    if args.relabel:
        n = 0
        for r in rows:
            if r[4] == "dropped:us-bytes-differ" and us_places.get(r[0], "-") in ("-", ""):
                r[4] = "staged"
                n += 1
        save_rows(rows, tsv)
        print("relabeled %d dropped rows to staged" % n)
    todo = [r for r in rows if r[4] in ("staged", "tried")
            and PLACE_RE.match(primary_place(r[3]))]
    if args.limit:
        todo = todo[:args.limit]
    cat = catalogue_names()
    log_path = SPLIT / f"{args.half}_log.tsv"
    landed = []
    log_lines = []

    for row in todo:
        name, file, size, place, _ = row
        place0 = primary_place(place)
        m = PLACE_RE.match(place0)
        if m is None:
            row[4] = "deferred:not-main"
            log_lines.append((name, "place", row[4] + " " + place[:40]))
            continue
        prog, sec = m.group(1), m.group(2)
        addr, psize = int(m.group(3), 16), int(m.group(4))
        if prog == "frontbin":
            row[4] = "deferred:frontbin-tooling"
            log_lines.append((name, "place", row[4]))
            continue
        if prog.startswith("level_"):
            lv = "L" + prog[6:8]
            if name not in cat:
                # No US place address: PAL and US overlay ELFs lay out .text at
                # different bases, so pal-place bytes cannot be compared against
                # the US disc. Regenerate the US catalogue (tools/split_overlays.py
                # over $OVERLAYS) and re-run; until then this is deferred, not dropped.
                row[4] = "deferred:overlay-no-us-place"
                log_lines.append((name, "place", row[4]))
                continue
            land_dir = overlay_land_dir(prog[6:8])
            pal_elf = us_elf = cat_file = cat_cols = None
        else:
            pal_elf = ROOT / "baserom" / "pal" / "main.elf"
            us_elf = ROOT / "baserom" / "us" / "main.elf"
            cat_file = ROOT / "config" / "functions.tsv"
            cat_cols = None
            land_dir = None
        # 1. claim (skip if another owner holds it)
        cl = subprocess.run([str(VENV_PY), "tools/claims.py", "who", name],
                            cwd=str(ROOT), capture_output=True, text=True)
        parts = cl.stdout.strip().split()
        held = parts[1] if len(parts) > 1 and parts[1] != "-" else None
        if held and held != args.owner:
            row[4] = "skipped:held-by-" + held
            log_lines.append((name, "claim", row[4]))
            continue
        if not held:
            subprocess.run([str(VENV_PY), "tools/claims.py", "claim", args.owner, name],
                           cwd=str(ROOT), capture_output=True, text=True)
        # 2. stage candidate
        work = ROOT / "build" / "try" / name
        work.mkdir(parents=True, exist_ok=True)
        cand = work / "p1.c"
        shutil.copyfile(ROOT / file, cand)
        # 3. catalogue row, verified against both discs
        if name not in cat and pal_elf is not None:
            pb = elf_bytes(pal_elf, sec, addr, psize)
            ub = elf_bytes(us_elf, sec, addr, psize)
            if pb is None or ub is None or pb != ub:
                row[4] = "dropped:us-bytes-differ"
                log_lines.append((name, "catalog", row[4]))
                continue
            with open(cat_file, "a", encoding="utf-8") as f:
                if cat_cols is None:
                    f.write("%s\t0x%08X\t0x%X\t%s\n" % (name, addr, psize, seg_for(sec)))
                else:
                    f.write("%s\t0x%08X\t0x%X\t%s\t%s\n"
                            % (name, addr, psize, cat_cols[0], cat_cols[1]))
            cat.add(name)
            tf.layout.catalogue.cache_clear()
            log_lines.append((name, "catalog", "row added in " + cat_file.name))
        # 4. verdict: compile via cc.sh under an explicit Git Bash path (try_func's
        # own bash resolution mis-resolves on this box), compare in-process.
        work.mkdir(parents=True, exist_ok=True)
        objdir = work / "obj"
        objdir.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(cand, objdir / "0_p1.c")
        obj = objdir / "p1.o"
        obj.unlink(missing_ok=True)
        ctext = cand.read_text(encoding="utf-8", errors="replace")
        cflags = []
        if ctext.startswith("/* cflags:"):
            cflags = ctext[len("/* cflags:"):ctext.index("*/")].split()
        cv = subprocess.run([GIT_BASH, "tools/cc.sh",
                             "build/try/%s/obj/0_p1.c" % name,
                             "build/try/%s/obj/p1.o" % name] + cflags,
                            cwd=str(ROOT), capture_output=True, text=True)
        (work / "p1_direct.log").write_text(cv.stdout + cv.stderr,
                                            encoding="utf-8", errors="replace")
        found = tf.compiled(obj, name) if obj.exists() else None
        verdict = tf.compare(name, found, False) if found else "COMPILE"
        key = "EXACT" if "EXACT" in verdict else \
              "SIZE" if verdict.startswith("SIZE") else \
              "BYTES" if verdict.startswith("BYTES") else \
              "COMPILE" if "COMPILE" in verdict else "OTHER"
        log_lines.append((name, key, verdict[:80]))
        # 5. land EXACT
        if key == "EXACT":
            subprocess.run([str(VENV_PY), "tools/claims.py", "lock", args.owner],
                           cwd=str(ROOT), capture_output=True, text=True)
            seg = seg_for(sec)
            dest = land_dir / ("%08X.c" % addr) if land_dir \
                else ROOT / "src" / area_dir(seg) / ("%08X.c" % addr)
            dest.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(cand, dest)
            subprocess.run([str(VENV_PY), "tools/claims.py", "unlock", args.owner],
                           cwd=str(ROOT), capture_output=True, text=True)
            row[4] = "exact"
            landed.append(dest.relative_to(ROOT).as_posix())
        else:
            row[4] = "tried:" + key
    save_rows(rows, tsv)

    stamp = datetime.datetime.now().isoformat(timespec="seconds")
    with open(log_path, "a", encoding="utf-8") as f:
        for name, kind, info in log_lines:
            f.write("%s\t%s\t%s\t%s\n" % (stamp, args.half, name, kind + "\t" + info))

    keys = ["staged", "tried", "exact", "dropped", "deferred", "skipped"]
    summary = ["# Batch-10 progress", "", "Updated %s by %s (%s)." % (stamp, args.owner, args.half), ""]
    summary.append("| half | " + " | ".join(keys) + " |")
    summary.append("|---|" + "---|" * len(keys))
    for half in ("ai_a", "ai_b"):
        try:
            rs = load_rows(half)[0]
        except FileNotFoundError:
            continue
        c = {k: 0 for k in keys}
        for r in rs:
            k = r[4].split(":")[0]
            if k in c:
                c[k] += 1
        summary.append("| %s | " % half + " | ".join(str(c[k]) for k in keys) + " |")
    (ROOT / "BATCH10_PROGRESS.md").write_text("\n".join(summary) + "\n", encoding="utf-8")

    # Keep the repo's progress report in step with this run: build objects for
    # anything just landed, then a full map regen and the report the workbench
    # bars read. A refused regen leaves the report untouched and says so.
    for rel in landed:
        area = Path(rel).parent.name
        addr = Path(rel).stem.upper()
        if area not in ("core", "net", "game"):
            continue
        src = ROOT / rel
        obj = ROOT / "build" / "obj" / ("%s_%s.o" % (area, addr))
        if obj.exists():
            continue
        first = src.read_text(encoding="utf-8", errors="replace").splitlines()[:1]
        flags = []
        if first and first[0].startswith("/* cflags:"):
            flags = first[0][len("/* cflags:"):first[0].index("*/")].split()
        for try_flags in (flags, []):
            r = subprocess.run([GIT_BASH, "tools/cc.sh",
                                rel.replace(os.sep, "/"),
                                "build/obj/%s_%s.o" % (area, addr)] + try_flags,
                               cwd=str(ROOT), capture_output=True, text=True)
            if obj.exists():
                break
        if not obj.exists():
            print("  obj build failed for %s" % rel)
    regen = subprocess.run([str(VENV_PY), "tools/match_map.py", "--version", "us", "--write"],
                           cwd=str(ROOT), capture_output=True, text=True)
    if regen.returncode == 0:
        # full regen drops the restored #112-batch matches; re-add them before
        # the report so the found-function record stays on the bars
        subprocess.run([str(VENV_PY), "build/restore_matches.py"],
                       cwd=str(ROOT), capture_output=True, text=True)
        subprocess.run([str(VENV_PY), "tools/progress.py", "--write"],
                       cwd=str(ROOT), capture_output=True, text=True)
        print("progress regenerated (match_map regen + restore + report)")
    else:
        tail = (regen.stderr or regen.stdout).strip().splitlines()[-1:] or [""]
        print("match_map regen refused, progress report untouched: " + tail[0])

    print("run %s: landed=%d verdicts=%d" % (args.half, len(landed), len(log_lines)))
    for name, kind, info in log_lines:
        print("  %s %s %s" % (name, kind, info))

    if args.commit and (landed or args.force):
        if len(landed) < 10 and not args.force:
            print("commit skipped: %d landed (<10 per AGENTS.md; use --force)" % len(landed))
        else:
            paths = landed + ["config/functions.tsv", "BATCH10_PROGRESS.md"]
            git(["add"] + paths)
            git(["commit", "-m", "Port %d PAL-matched functions to US (%s): %s"
                 % (len(landed), args.half, ", ".join(Path(p).stem for p in landed[:10]))])
            print("committed %d files" % len(paths))
            if args.push and WORKBENCH.is_dir():
                wb = WORKBENCH / "docs" / "batch10"
                wb.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(ROOT / "BATCH10_PROGRESS.md", wb / "BATCH10_PROGRESS.md")
                shutil.copyfile(tsv, wb / ("%s.tsv" % args.half))
                if log_path.exists():
                    shutil.copyfile(log_path, wb / ("%s_log.tsv" % args.half))
                git(["add", "docs/batch10"], cwd=WORKBENCH)
                git(["commit", "-m", "Batch-10 progress copy (%s)" % args.half], cwd=WORKBENCH)
                print("workbench repo committed")
            if args.push:
                r = git(["push", "origin", "HEAD"])
                print("decomp push:", (r.stdout + r.stderr).strip().splitlines()[-1:] or ["ok"])
                if WORKBENCH.is_dir():
                    r2 = git(["push", "origin", "HEAD"], cwd=WORKBENCH)
                    print("workbench push:", (r2.stdout + r2.stderr).strip().splitlines()[-1:] or ["ok"])


if __name__ == "__main__":
    main()