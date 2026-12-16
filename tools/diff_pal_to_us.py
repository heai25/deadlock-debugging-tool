#!/usr/bin/env python3
"""Match PAL (SCES_532.85) functions to their US (SCUS_974.65) counterparts by a
masked R5900 opcode/register fingerprint -- for the cases the name join in map.tsv
does not cover, and to verify the ones it does.

Why this exists (grounded in this repo, Dec 2026):
  * config/pal/map.tsv and config/us/map.tsv share function names, so a mapped
    function already carries both places. But most do NOT share an address: the
    func_XXXXXXXX name encodes the US address and PAL relayouts around it, so the
    two regions sit at different addresses for the majority of functions (level
    functions are ~entirely shifted). A tool that only has a PAL address -- from
    retail disasm, an unmapped slot, a crash -- therefore still needs a binary
    fingerprint to reach the US side.
  * Masking j/jal targets and lui/addiu/load-store immediates lets the same
    function match across the regional relayout. The residual score separates
    EXACT (identical code) from DIFF (regional branch/constant tweaks) and
    NO_MATCH (a PAL-only 50/60 Hz or language routine).

Scope: main-executable functions by default (baserom/pal/main.elf ->
baserom/SCUS_974.65.elf). Level functions live in per-level ELFs; point --pal-elf
and --us-elf at a matching level pair to fingerprint those.

Usage:
  python tools/diff_pal_to_us.py --addrs 0x004B2508 0x004B0FE8
  python tools/diff_pal_to_us.py --addrs 0x004B2508 --check-map
"""
import argparse
import re
import struct
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent

# R5900 opcodes that carry a 16-bit immediate/offset (masked when rs is not $zero/$sp).
MEM_IMM_OPCODES = {
    0x09, 0x0C, 0x0D, 0x0F,                               # addiu, andi, ori, lui
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,      # lb..lwu / sb..sw
    0x28, 0x29, 0x2A, 0x2B, 0x2E,                        # sb..swr family
    0x31, 0x39, 0x37, 0x3F,                              # lwc1, swc1, ld, sd
    0x1E, 0x1F,                                          # lq, sq
}


def read_elf_text(elf_path: Path):
    """PT_LOAD executable segments of a PS2 image (ELF32, little-endian)."""
    data = Path(elf_path).read_bytes()
    if len(data) < 0x34 or data[:4] != b"\x7fELF":
        raise ValueError(f"{elf_path}: not an ELF")
    e_phoff, = struct.unpack_from("<I", data, 0x1C)
    e_phentsize, e_phnum = struct.unpack_from("<HH", data, 0x2A)
    segs = []
    for i in range(e_phnum):
        off = e_phoff + i * e_phentsize
        if off + 32 > len(data):
            break
        p_type, p_offset, p_vaddr, _p_paddr, p_filesz, _p_memsz, p_flags, _p_align = \
            struct.unpack_from("<IIIIIIII", data, off)
        if p_type == 1 and (p_flags & 1) and p_filesz > 0:      # PT_LOAD + PF_X
            segs.append((p_vaddr, data[p_offset:p_offset + p_filesz]))
    return segs


def _words_in(segs, vaddr, count):
    for base, blob in segs:
        if base <= vaddr < base + len(blob):
            rel = vaddr - base
            avail = min(count, (len(blob) - rel) // 4)
            return list(struct.unpack_from(f"<{avail}I", blob, rel)) if avail > 0 else []
    return []


def mask_insn(insn: int) -> int:
    op = (insn >> 26) & 0x3F
    rs = (insn >> 21) & 0x1F
    if op in (0x02, 0x03):                 # j / jal: mask the 26-bit target
        return insn & 0xFC000000
    if op == 0x0F:                         # lui: mask the upper-address immediate
        return insn & 0xFFFF0000
    if op in MEM_IMM_OPCODES and rs not in (0, 29):
        return insn & 0xFFFF0000           # keep $zero constants & $sp frame offsets
    return insn


def extract_fn_words(segs, start, max_insns=512):
    raw = _words_in(segs, start, max_insns)
    out = []
    for i, w in enumerate(raw):
        out.append(w)
        if w == 0x03E00008 and i + 1 < len(raw):        # jr $ra + one delay slot
            out.append(raw[i + 1])
            break
    return out


def find_best_us_match(pal_words, us_segs, hint, window=0x4000):
    """Sliding-window masked match. Returns (us_addr, score) or None below 0.70."""
    pal_masked = [mask_insn(w) for w in pal_words]
    n = len(pal_masked)
    if n < 2:
        return None
    best_score, best_addr = 0.0, None
    for lo, hi in ((max(0x00100000, hint - window), hint + window), (0x00100000, 0x00800000)):
        for base, blob in us_segs:
            s_lo = max(base, lo) & ~3
            s_hi = min(base + len(blob) - n * 4, hi)
            if s_lo >= s_hi:
                continue
            words = struct.unpack_from(f"<{(s_hi - s_lo) // 4 + n}I", blob, s_lo - base)
            masked = [mask_insn(w) for w in words]
            for idx in range(len(masked) - n + 1):
                if masked[idx] != pal_masked[0]:                     # first-word filter
                    continue
                hits = sum(1 for a, b in zip(pal_masked, masked[idx:idx + n]) if a == b)
                score = hits / n
                if score > best_score:
                    best_score, best_addr = score, s_lo + idx * 4
                if best_score == 1.0:
                    return best_addr, best_score
        if best_score >= 0.999:
            break
    return (best_addr, best_score) if best_score >= 0.70 else None


def load_us_addr_index():
    """{us_address: name} from config/us/map.tsv, for the --check-map cross-check."""
    idx = {}
    m = REPO / "config" / "us" / "map.tsv"
    if not m.exists():
        return idx
    place = re.compile(r"^(?:main:[\w.]+|level_\d\d:\.text):([0-9A-Fa-f]+):")
    for line in m.read_text(encoding="utf-8", errors="ignore").splitlines():
        if line.startswith("#") or not line.strip():
            continue
        c = line.split("\t")
        for field in c[4:]:
            for part in field.split(","):
                mm = place.match(part.strip())
                if mm:
                    idx.setdefault(int(mm.group(1), 16), c[0])
    return idx


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--pal-elf", type=Path, default=REPO / "baserom" / "pal" / "main.elf")
    ap.add_argument("--us-elf", type=Path, default=REPO / "baserom" / "SCUS_974.65.elf")
    ap.add_argument("--addrs", nargs="+", required=True, help="PAL addresses (hex), e.g. 0x004B2508")
    ap.add_argument("--delta-hint", type=lambda x: int(x, 0), default=-0x10,
                    help="first-search center around pal_addr+delta (default -0x10)")
    ap.add_argument("--check-map", action="store_true",
                    help="also report the us/map.tsv name recorded at the found US address")
    args = ap.parse_args()

    pal_segs = read_elf_text(args.pal_elf)
    us_segs = read_elf_text(args.us_elf)
    us_index = load_us_addr_index() if args.check_map else {}

    for hex_str in args.addrs:
        pal_addr = int(hex_str, 16)
        words = extract_fn_words(pal_segs, pal_addr)
        if not words:
            print(f"PAL {pal_addr:08X} -> NOT_IN_ELF (no executable bytes there)")
            continue
        res = find_best_us_match(words, us_segs, pal_addr + args.delta_hint)
        if not res:
            print(f"PAL {pal_addr:08X} -> NO_MATCH (likely PAL-only 50/60Hz or language routine)")
            continue
        us_addr, score = res
        status = "EXACT" if score >= 0.999 else f"DIFF ({score * 100:.1f}%)"
        tail = ""
        if args.check_map:
            name = us_index.get(us_addr)
            tail = f"  [us/map.tsv: {name}]" if name else "  [us/map.tsv: unmapped]"
        print(f"PAL {pal_addr:08X} -> US {us_addr:08X}  [{status}, {len(words) * 4}B]{tail}")


if __name__ == "__main__":
    main()