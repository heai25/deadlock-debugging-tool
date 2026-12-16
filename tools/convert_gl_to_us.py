import argparse
import re
from pathlib import Path

PLACEMENT_RE = re.compile(r"^([^:]+):([^:]+):([0-9A-Fa-f]+):(\d+)$")
HEX_ADDR_RE = re.compile(r"^(0x)?([0-9A-Fa-f]{6,8})\b(.*)$")


def parse_placements(placement_field: str):
    results = []
    for part in placement_field.split(","):
        m = PLACEMENT_RE.match(part.strip())
        if m:
            bin_name, sec_name, addr_hex, size_str = m.groups()
            results.append((bin_name, sec_name, int(addr_hex, 16), int(size_str)))
    return results


def load_map_tsv(path: Path):
    """
    Returns:
      by_name: dict[decomp_name, (bin_name, sec_name, addr, size)]
      by_addr: dict[addr, (decomp_name, size)]  (prefers main: entries)
    """
    by_name = {}
    by_addr = {}

    with path.open("r", encoding="utf-8") as f:
        for line in f:
            line = line.rstrip("\r\n")
            if not line or line.startswith("#"):
                continue
            cols = line.split("\t")
            if len(cols) < 5:
                continue

            decomp_name = cols[0].strip()
            placements = parse_placements(cols[4])
            if not placements:
                continue

            # Prefer 'main' placement over overlays
            chosen = next((p for p in placements if p[0] == "main"), placements[0])
            by_name[decomp_name] = chosen

            for bin_name, sec_name, addr, size in placements:
                if bin_name == "main" or addr not in by_addr:
                    by_addr[addr] = (decomp_name, size)

    return by_name, by_addr


def resolve_pal_to_us(pal_addr: int, pal_by_addr, pal_by_name, us_by_name):
    """
    Resolves an exact PAL function address or an interior split-entry address
    to its corresponding US address + decomp function name.
    """
    if pal_addr in pal_by_addr:
        decomp_name, _ = pal_by_addr[pal_addr]
        if decomp_name in us_by_name:
            _, _, us_addr, us_size = us_by_name[decomp_name]
            return us_addr, us_size, decomp_name, 0

    # Check if pal_addr is an interior split entry inside a known PAL function
    for decomp_name, (bin_name, _, p_start, p_size) in pal_by_name.items():
        if bin_name != "main":
            continue
        if p_start < pal_addr < (p_start + p_size):
            delta = pal_addr - p_start
            if decomp_name in us_by_name:
                _, _, us_start, us_size = us_by_name[decomp_name]
                if delta < us_size:
                    return us_start + delta, us_size - delta, f"{decomp_name}+0x{delta:X}", delta

    return None


def main():
    ap = argparse.ArgumentParser(description="Translate ratchet-gladiator-native PAL tables to USA SCUS-97465")
    ap.add_argument("--us-map", type=Path, required=True, help="Path to rac4-decomp/config/us/map.tsv")
    ap.add_argument("--pal-map", type=Path, required=True, help="Path to rac4-decomp/config/pal/map.tsv")
    ap.add_argument("--pal-bounds", type=Path, required=True, help="Path to ratchet-gladiator-native/port/fn_bounds_gl.tsv")
    ap.add_argument("--pal-stubs", type=Path, required=True, help="Path to ratchet-gladiator-native/port/stubs.txt")
    ap.add_argument("--out-bounds", type=Path, default=Path("fn_bounds_us.tsv"), help="Output US bounds TSV")
    ap.add_argument("--out-stubs", type=Path, default=Path("stubs_us.txt"), help="Output US stubs TXT")
    args = ap.parse_args()

    us_by_name, _ = load_map_tsv(args.us_map)
    pal_by_name, pal_by_addr = load_map_tsv(args.pal_map)

    # 1. Build fn_bounds_us.tsv from all US main: entries + any split entries from fn_bounds_gl.tsv
    us_bounds = {}  # addr -> (size, name)
    for decomp_name, (bin_name, _, us_addr, us_size) in us_by_name.items():
        if bin_name == "main":
            us_bounds[us_addr] = (us_size, decomp_name)

    unmapped_bounds = []
    with args.pal_bounds.open("r", encoding="utf-8") as f:
        for line in f:
            raw = line.strip()
            if not raw or raw.startswith("#"):
                continue
            parts = raw.split("\t") if "\t" in raw else raw.split()
            try:
                pal_addr = int(parts[0], 16)
            except ValueError:
                continue

            resolved = resolve_pal_to_us(pal_addr, pal_by_addr, pal_by_name, us_by_name)
            if resolved:
                us_addr, us_size, label, delta = resolved
                if delta > 0 and us_addr not in us_bounds:
                    us_bounds[us_addr] = (us_size, label)
            else:
                unmapped_bounds.append(raw)

    with args.out_bounds.open("w", encoding="utf-8", newline="\n") as out:
        for addr in sorted(us_bounds):
            size, name = us_bounds[addr]
            out.write(f"0x{addr:08X}\t{size}\t{name}\n")

    # 2. Translate port/stubs.txt -> stubs_us.txt
    translated_stubs = 0
    unmapped_stubs = []
    with args.pal_stubs.open("r", encoding="utf-8") as f, args.out_stubs.open("w", encoding="utf-8", newline="\n") as out:
        for line in f:
            stripped = line.strip()
            if not stripped or stripped.startswith("#"):
                out.write(line)
                continue

            m = HEX_ADDR_RE.match(stripped)
            if not m:
                out.write(line)
                continue

            prefix, hex_str, rest = m.groups()
            pal_addr = int(hex_str, 16)
            resolved = resolve_pal_to_us(pal_addr, pal_by_addr, pal_by_name, us_by_name)

            if resolved:
                us_addr, _, label, _ = resolved
                fmt_addr = f"0x{us_addr:08X}" if prefix else f"{us_addr:08x}"
                out.write(f"{fmt_addr}{rest}  # {label} (PAL 0x{pal_addr:08X})\n")
                translated_stubs += 1
            else:
                out.write(f"# UNMAPPED_PAL: {line}")
                unmapped_stubs.append(stripped)

    print(f"[+] Wrote {len(us_bounds)} US function bounds to {args.out_bounds}")
    print(f"[+] Translated {translated_stubs} stubs to {args.out_stubs} ({len(unmapped_stubs)} unmapped)")
    if unmapped_stubs:
        print("\n[!] Unmapped stubs (review for PAL-only 60Hz/region hooks):")
        for item in unmapped_stubs:
            print(f"    {item}")


if __name__ == "__main__":
    main()