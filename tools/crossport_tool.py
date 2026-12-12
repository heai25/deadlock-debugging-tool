#!/usr/bin/env python3
"""Cross-port donor matcher: join RAC4 functions against public decomp catalogues.

The donor decomp (default: rac2-decomp-master next to this repo) keeps every
function with a structural fingerprint, its size, places and a readable name.
RAC4's own catalogue (config/pal/functions.tsv) carries the same fingerprint
column, so a join on fingerprint finds donor C that RAC4 can adapt. This tool
automates what config/pal/crossgame_sources.tsv records by hand.

Commands:
  --status                 donor repo, catalogue sizes, target counts, index freshness
  --index                  build the donor fingerprint index (build/crossport/donor_index.json)
  --match                  join the RAC4 target catalogue with the donor index
                           (--only-open drops functions whose map.tsv status is "match")
  --find FUNC              donor candidates for one RAC4 function
  --donor-func FUNC        RAC4 functions sharing a fingerprint with a donor function
  --name SYM               readable name of a donor symbol

Output lives in build/crossport/ (ignored). Fingerprints identify candidates
only; acceptance still requires the RAC4 retail audit (tools/try_func.py,
tools/build.py). Nothing here writes to src/ or to the catalogues.
"""
import argparse
import json
import re
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
BUILD = REPO / "build" / "crossport"
FUNC_TOKEN = re.compile(rb"\b(func_[A-Za-z0-9_]+)\b")


def index_path(donor):
    """One index file per donor repo, so rac2 and rac3 never overwrite each other."""
    return BUILD / f"donor_index_{Path(donor).name}.json"


def read_table(path):
    """(columns, rows) from a TSV whose first comment line names the columns."""
    if not path.is_file():
        raise SystemExit(f"missing catalogue: {path}")
    cols, rows = None, []
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        if not line.strip():
            continue
        if line.startswith("#"):
            # the column header is the first tabbed comment line; prose comments have none
            if cols is None and "\t" in line:
                cols = [c.split(" ")[0].strip() for c in line.lstrip("#").strip().split("\t")]
            continue
        if cols is None:
            continue
        rows.append(dict(zip(cols, line.rstrip("\n").split("\t"))))
    if cols is None:
        raise SystemExit(f"{path}: no column header found")
    return cols, rows


def load_names(donor, region=""):
    """{symbol: readable name} — config/names.tsv, then the region's, then us/."""
    path = None
    for cand in (donor / "config" / "names.tsv",
                 donor / "config" / region / "names.tsv",
                 donor / "config" / "us" / "names.tsv"):
        if cand.is_file():
            path = cand
            break
    if path is None:
        return {}
    out = {}
    for row in read_table(path)[1]:
        sym = row.get("symbol", "").strip()
        name = row.get("name", "").strip()
        if sym and name:
            out[sym] = name
    return out


IDENT_TOKEN = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
ASM_FUNC_LINE = re.compile(r"\b(?:ASM_FUNC|GLOBAL_ASM)\s*\(.*\b(func_[A-Za-z0-9_]+)")
INCLUDE_ASM_LINE = re.compile(r"\bINCLUDE_ASM\s*\(.*\b(func_[A-Za-z0-9_]+)")
# a definition line starts at column 0 with type tokens, never with extern
FUNC_DEF_LINE = re.compile(r"^(?!extern\b)[A-Za-z_][A-Za-z0-9_ \*]*\b(func_[A-Za-z0-9_]+)\s*\(")
READABLE_DEF_LINE = r"^(?!extern\b)[A-Za-z_][A-Za-z0-9_ \*]*\b{ident}\s*\("
# donor kinds, strongest evidence first: "c" = real C exists to adapt,
# "asm" = ASM_FUNC/GLOBAL_ASM handwritten assembly, "marker" = INCLUDE_ASM
# stub (the donor never wrote C for it), "unknown" = only mentions found.
KIND_C, KIND_ASM, KIND_MARKER, KIND_UNKNOWN = "c", "asm", "marker", "unknown"
KIND_RANK = {KIND_UNKNOWN: 0, KIND_MARKER: 1, KIND_ASM: 2, KIND_C: 3}


def opens_body(lines, i):
    """True when lines[i] opens a definition body: a '{' on the line, or one
    on the next line when the statement does not end in ';'. A prototype
    ('void func_X(void);') never opens a body, so it is not a definition."""
    if "{" in lines[i]:
        return True
    if lines[i].rstrip().endswith(";"):
        return False
    return i + 1 < len(lines) and lines[i + 1].lstrip().startswith("{")


def scan_c_paths(donor, names):
    """({func symbol: relative src path}, {func symbol: kind}).

    Only definitions count: a column-0 non-extern line defining the func_ name
    and opening a body, an ASM_FUNC/GLOBAL_ASM marker, an INCLUDE_ASM marker,
    or a column-0 non-extern line defining a readable name that names.tsv maps
    to the symbol. Files that merely mention a symbol (extern declarations,
    prototypes, calls, comments) are a fallback for the path only, kind
    "unknown" — a symbol with no definition is not adaptable donor C. Where
    evidence conflicts, the strongest kind wins.
    """
    name_to_sym = {readable: sym for sym, readable in names.items()}
    best = {}  # sym -> (kind, rel); strongest evidence wins

    def note(sym, kind, rel):
        current = best.get(sym)
        if current is None or KIND_RANK[kind] > KIND_RANK[current[0]]:
            best[sym] = (kind, rel)

    src = donor / "src"
    if not src.is_dir():
        return {}, {}
    mentions = {}
    for path in sorted(src.rglob("*.c")):
        rel = path.relative_to(donor).as_posix()
        try:
            body = path.read_bytes()
        except OSError:
            continue
        for match in FUNC_TOKEN.findall(body):
            mentions.setdefault(match.decode("ascii"), rel)
        text = body.decode("utf-8", "replace")
        lines = text.splitlines()
        for idx, line in enumerate(lines):
            for sym in ASM_FUNC_LINE.findall(line):
                note(sym, KIND_ASM, rel)
            for sym in INCLUDE_ASM_LINE.findall(line):
                note(sym, KIND_MARKER, rel)
            match = FUNC_DEF_LINE.match(line)
            if match and opens_body(lines, idx):
                note(match.group(1), KIND_C, rel)
            for ident in set(IDENT_TOKEN.findall(line)):
                sym = name_to_sym.get(ident)
                if not sym or best.get(sym, ("", ""))[0] == KIND_C:
                    continue
                if (re.match(READABLE_DEF_LINE.format(ident=re.escape(ident)), line)
                        and opens_body(lines, idx)):
                    note(sym, KIND_C, rel)
    for sym, rel in mentions.items():
        if sym not in best:
            best[sym] = (KIND_UNKNOWN, rel)
    return ({s: rel for s, (kind, rel) in best.items()},
            {s: kind for s, (kind, rel) in best.items()})


def build_index(donor, region):
    """Donor catalogue rows keyed by fingerprint, plus names, src paths and boot rows.

    Two donor layouts are supported: per-region catalogues (rac2: config/<region>/
    levels/functions.tsv) and a shared one (rac3: config/levels/functions.tsv).
    """
    levels = None
    for cand in (donor / "config" / region / "levels" / "functions.tsv",
                 donor / "config" / "levels" / "functions.tsv"):
        if cand.is_file():
            levels = cand
            break
    if levels is None:
        raise SystemExit(f"no level catalogue under {donor}/config (tried "
                         f"config/{region}/levels/ and config/levels/)")
    boot = donor / "config" / region / "boot" / "functions.tsv"
    cols, rows = read_table(levels)
    if "fingerprint" not in cols:
        raise SystemExit(f"{levels}: no fingerprint column")
    by_fp = {}
    for row in rows:
        fp = row.get("fingerprint", "").strip()
        if not fp or fp == "-":
            continue
        by_fp.setdefault(fp, []).append({
            "name": row.get("name", ""),
            "kind": row.get("kind", ""),
            "size": int(row.get("size", "0") or 0),
            "levels": row.get("levels", ""),
            "places": row.get("places", ""),
        })
    boot_rows = []
    if boot.is_file():
        boot_rows = [
            {"name": r.get("name", ""), "address": r.get("address", ""),
             "size": int(r.get("size", "0") or 0)}
            for r in read_table(boot)[1]
        ]
    names = load_names(donor, region)
    paths, kinds = scan_c_paths(donor, names)
    return {
        "donor": donor.name,
        "region": region,
        "by_fingerprint": by_fp,
        "names": names,
        "paths": paths,
        "kinds": kinds,
        "boot": boot_rows,
    }


def write_index(donor, region):
    BUILD.mkdir(parents=True, exist_ok=True)
    index = build_index(donor, region)
    index_path(donor).write_text(json.dumps(index), encoding="utf-8")
    return index


def load_index(donor):
    path = index_path(donor)
    if not path.is_file():
        raise SystemExit(f"no donor index for {donor} — run --index --donor {donor} first")
    return json.loads(path.read_text(encoding="utf-8"))


def donor_label(donor):
    stem = donor.name
    for suffix in ("-master", "-main"):
        if stem.endswith(suffix):
            stem = stem[: -len(suffix)]
    return f"OpenRAC/{stem}" if stem.startswith("rac") else stem


def target_rows(target):
    cols, rows = read_table(target)
    if "fingerprint" not in cols:
        raise SystemExit(f"{target}: no fingerprint column — level catalogues only")
    return rows


def matched_names(map_path):
    """RAC4 names whose map.tsv status is 'match' (C already builds to the disc).

    map.tsv has prose comments and fixed columns: name, source file, status,
    catalogue name, places, closeness — so it is parsed by position, not header.
    """
    out = set()
    if not map_path.is_file():
        return out
    for line in map_path.read_text(encoding="utf-8", errors="replace").splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        fields = line.split("\t")
        if len(fields) >= 3 and fields[2].strip() == "match":
            out.add(fields[0].strip())
    return out


def candidate_rows(index, target_row, donor, min_size=0):
    """Join one RAC4 row with every donor row sharing its fingerprint."""
    fp = target_row.get("fingerprint", "").strip()
    size = int(target_row.get("size", "0") or 0)
    if size < min_size:
        return []
    label = donor_label(donor)
    out = []
    for d in index["by_fingerprint"].get(fp, []):
        if d["size"] < min_size:
            continue
        out.append({
            "rac4_name": target_row.get("name", ""),
            "rac4_size": size,
            "fingerprint": fp,
            "repository": label,
            "donor_func": d["name"],
            "donor_name": index["names"].get(d["name"], ""),
            "donor_path": index["paths"].get(d["name"], ""),
            "donor_kind": index.get("kinds", {}).get(d["name"], "unknown"),
            "catalog_kind": d["kind"],
            "donor_size": d["size"],
            "donor_places": d["places"],
            "status": "exact" if d["size"] == size else "fp-only",
        })
    return out


def write_matches(rows, out_tsv):
    out_tsv.parent.mkdir(parents=True, exist_ok=True)
    cols = ["name", "repository", "commit", "path", "reference_function",
            "fingerprint", "donor_name", "donor_size", "donor_kind", "status"]
    lines = ["# Cross-port donor candidates (tools/crossport_tool.py --match).",
             "# Fingerprints identify candidates only; acceptance requires RAC4 retail audits.",
             "# donor_kind: c = donor C exists to adapt; asm = ASM_FUNC handwritten assembly;",
             "# marker = INCLUDE_ASM stub (donor never wrote C); unknown = no donor file found.",
             "\t".join(cols)]
    for r in rows:
        lines.append("\t".join([
            r["rac4_name"], r["repository"], "", r["donor_path"],
            r["donor_func"], r["fingerprint"], r["donor_name"],
            str(r["donor_size"]), r.get("donor_kind", "unknown"), r["status"],
        ]))
    out_tsv.write_text("\n".join(lines) + "\n", encoding="utf-8")
    out_tsv.with_suffix(".json").write_text(json.dumps(rows, indent=1), encoding="utf-8")


RESERVED = BUILD / "reserved_112.txt"


def cmd_refresh_reserved(args):
    """Cache the function names reserved in the OpenRAC coordination issue.

    gh issue view 112 --repo OpenRAC/rac4-decomp --comments, then every
    func_... token in the comments. The list is a floor, not a ceiling: it
    excludes anything any contributor currently holds.
    """
    import subprocess
    proc = subprocess.run(
        ["gh", "issue", "view", "112", "--repo", "OpenRAC/rac4-decomp", "--comments"],
        capture_output=True, text=True, encoding="utf-8", errors="replace")
    if proc.returncode != 0:
        raise SystemExit(f"gh issue view failed: {proc.stderr.strip()[:200]}")
    names = sorted(set(re.findall(r"func_[A-Za-z0-9_]+", proc.stdout)))
    BUILD.mkdir(parents=True, exist_ok=True)
    RESERVED.write_text("\n".join(names) + "\n", encoding="utf-8")
    print(f"{len(names)} reserved function names cached in {RESERVED}")


def cmd_triage(args):
    """Keep only candidates an agent can actually adapt: donor C exists
    (donor_kind 'c') and the RAC4 function is not reserved in issue #112.
    Writes build/crossport/worklist_open.tsv, biggest donor first."""
    if not RESERVED.is_file():
        raise SystemExit("no reserved list — run --refresh-reserved first")
    reserved = {l.strip() for l in RESERVED.read_text(encoding="utf-8").splitlines()
                if l.strip()}
    rows = []
    for name in args.matches:
        src = BUILD / name
        if not src.is_file():
            raise SystemExit(f"no {src} — run --match for that donor first")
        rows.extend(json.loads(src.read_text(encoding="utf-8")))
    kept = [r for r in rows
            if r.get("donor_kind") == "c" and r["rac4_name"] not in reserved]
    ranked, counts = rank_matches(kept)
    cols = ["rac4_name", "rac4_size", "best_donor_func", "donor_name",
            "donor_size", "donor_path", "fingerprint", "all_donors"]
    lines = ["# Adaptable cross-port worklist: donor C exists, not reserved in #112.",
             "# Biggest donor first; acceptance requires RAC4 retail audits (tools/try_func.py).",
             "\t".join(cols)]
    for r in ranked:
        lines.append("\t".join([
            r["rac4_name"], str(r["rac4_size"]), r["donor_func"],
            r["donor_name"] or "-", str(r["donor_size"]), r["donor_path"],
            r["fingerprint"], str(counts[r["rac4_name"]]),
        ]))
    out = BUILD / "worklist_open.tsv"
    out.write_text("\n".join(lines) + "\n", encoding="utf-8")
    total = sum(r["donor_size"] for r in ranked)
    print(f"{len(reserved)} reserved names excluded; {len(ranked)} adaptable functions, "
          f"{total} donor bytes -> {out}")
    for r in ranked[: args.top]:
        print(f"  {r['rac4_name']} ({r['rac4_size']}B) <- {r['donor_func']} "
              f"{r['donor_name'] or '-'} ({r['donor_size']}B) {r['donor_path']}")


def cmd_status(args):
    donor = Path(args.donor)
    print(f"repo:   {REPO}")
    print(f"donor:  {donor} (exists: {donor.is_dir()})")
    if donor.is_dir():
        for region in ("pal", "us", "us2", "jp", "kr"):
            levels = donor / "config" / region / "levels" / "functions.tsv"
            if levels.is_file():
                n = sum(1 for _ in read_table(levels)[1])
                print(f"  donor {region}: {n} level rows")
    for target in ("config/pal/functions.tsv", "config/levels/functions.tsv"):
        path = REPO / target
        if path.is_file():
            n = sum(1 for _ in read_table(path)[1])
            print(f"target: {target} — {n} rows")
    for path in sorted(BUILD.glob("donor_index_*.json")) if BUILD.is_dir() else []:
        index = json.loads(path.read_text(encoding="utf-8"))
        print(f"index:  {path.name} — donor {index['donor']} region {index['region']}, "
              f"{len(index['by_fingerprint'])} fingerprints, {len(index['paths'])} src paths")
    if not list(BUILD.glob("donor_index_*.json")) if BUILD.is_dir() else True:
        print("index:  none — run --index first")


def cmd_index(args):
    donor = Path(args.donor)
    index = write_index(donor, args.region)
    print(f"indexed {donor} region {args.region}: "
          f"{len(index['by_fingerprint'])} fingerprints, {len(index['names'])} names, "
          f"{len(index['paths'])} src paths, {len(index['boot'])} boot rows "
          f"-> {index_path(donor)}")


def cmd_match(args):
    donor = Path(args.donor)
    index = load_index(donor)
    target = REPO / args.target
    rows = target_rows(target)
    skip = matched_names(REPO / args.map) if args.only_open else set()
    out_rows, matched = [], 0
    for row in rows:
        name = row.get("name", "")
        if name in skip:
            continue
        cands = candidate_rows(index, row, donor, args.min_size)
        if cands:
            matched += 1
            out_rows.extend(cands)
    out_tsv = BUILD / args.out
    write_matches(out_rows, out_tsv)
    exact = sum(1 for r in out_rows if r["status"] == "exact")
    print(f"{matched} of {len(rows)} RAC4 functions have donor candidates "
          f"({len(out_rows)} rows, {exact} size-exact; {len(skip)} already matched skipped; "
          f"min size {args.min_size})")
    print(f"wrote {out_tsv} and {out_tsv.with_suffix('.json')}")


def rank_matches(rows):
    """(ranked best-per-function rows, {function: donor count}), biggest donor first."""
    best, counts = {}, {}
    for r in rows:
        k = r["rac4_name"]
        counts[k] = counts.get(k, 0) + 1
        if k not in best or r["donor_size"] > best[k]["donor_size"]:
            best[k] = r
    return sorted(best.values(), key=lambda r: (-r["donor_size"], r["rac4_name"])), counts


def cmd_worklist(args):
    """Rank match output (one or more donors merged): one row per open RAC4
    function, biggest donor first."""
    rows = []
    for name in args.matches:
        src = BUILD / name
        if not src.is_file():
            raise SystemExit(f"no {src} — run --match for that donor first")
        rows.extend(json.loads(src.read_text(encoding="utf-8")))
    ranked, counts = rank_matches(rows)
    cols = ["rac4_name", "rac4_size", "best_donor_func", "donor_name",
            "donor_size", "donor_path", "fingerprint", "all_donors"]
    lines = ["# Ranked cross-port worklist: best donor per open RAC4 function, biggest first.",
             "# Candidates only; acceptance requires RAC4 retail audits (tools/try_func.py).",
             "\t".join(cols)]
    for r in ranked:
        lines.append("\t".join([
            r["rac4_name"], str(r["rac4_size"]), r["donor_func"],
            r["donor_name"] or "-", str(r["donor_size"]), r["donor_path"],
            r["fingerprint"], str(counts[r["rac4_name"]]),
        ]))
    out = BUILD / "worklist.tsv"
    out.write_text("\n".join(lines) + "\n", encoding="utf-8")
    total = sum(r["donor_size"] for r in ranked)
    print(f"{len(ranked)} open functions, {total} donor bytes -> {out}")
    for r in ranked[: args.top]:
        print(f"  {r['rac4_name']} ({r['rac4_size']}B) <- {r['donor_func']} "
              f"{r['donor_name'] or '-'} ({r['donor_size']}B) {r['donor_path']}")


def cmd_find(args):
    donor = Path(args.donor)
    index = load_index(donor)
    found = False
    for row in target_rows(REPO / args.target):
        if row.get("name", "") == args.find:
            found = True
            cands = candidate_rows(index, row, donor, args.min_size)
            print(f"{args.find}: size {row.get('size')}, fingerprint {row.get('fingerprint')}")
            if not cands:
                print("  no donor candidate with this fingerprint")
            for c in cands:
                print(f"  {c['status']}: {c['repository']} {c['donor_func']} "
                      f"({c['donor_name'] or 'unnamed'}) size {c['donor_size']} -> {c['donor_path']}")
    if not found:
        print(f"{args.find}: not in {args.target} (boot/core functions carry no catalogue fingerprint)")


def cmd_donor_func(args):
    index = load_index(Path(args.donor))
    hits = [(fp, d) for fp, rows in index["by_fingerprint"].items() for d in rows
            if d["name"] == args.donor_func]
    if not hits:
        print(f"{args.donor_func}: not in the donor index")
        return
    rows = target_rows(REPO / args.target)
    for fp, d in hits:
        print(f"{args.donor_func}: fingerprint {fp} (size {d['size']}, "
              f"{index['names'].get(d['name'], 'unnamed')})")
        for row in rows:
            if row.get("fingerprint", "").strip() == fp:
                print(f"  RAC4 {row.get('name')} size {row.get('size')}")


def cmd_name(args):
    index = load_index(Path(args.donor))
    name = index["names"].get(args.name)
    print(f"{args.name}: {name or 'no readable name in the donor names table'}")
    path = index["paths"].get(args.name)
    if path:
        print(f"  src: {path}")


def main():
    ap = argparse.ArgumentParser(description="Cross-port donor matcher (RAC4 vs public decomp catalogues).")
    ap.add_argument("--donor", default=str(REPO / "rac2-decomp-master"),
                    help="donor decomp repo (default: rac2-decomp-master next to this repo)")
    ap.add_argument("--region", default="pal", help="donor config region (default: pal)")
    ap.add_argument("--target", default="config/pal/functions.tsv",
                    help="RAC4 catalogue to match against (default: config/pal/functions.tsv)")
    ap.add_argument("--map", default="config/pal/map.tsv",
                    help="RAC4 map used by --only-open (default: config/pal/map.tsv)")
    ap.add_argument("--status", action="store_true")
    ap.add_argument("--index", action="store_true")
    ap.add_argument("--match", action="store_true")
    ap.add_argument("--only-open", action="store_true",
                    help="with --match: skip functions whose C already matches the disc")
    ap.add_argument("--out", default="matches.tsv",
                    help="with --match: output file name in build/crossport/")
    ap.add_argument("--min-size", type=int, default=16,
                    help="skip candidates below this byte size (default: 16; 0 keeps all)")
    ap.add_argument("--worklist", action="store_true",
                    help="rank the latest match output into build/crossport/worklist.tsv "
                         "(one row per function, biggest donor first; runs after --match)")
    ap.add_argument("--top", type=int, default=10, help="with --worklist: rows to print (default: 10)")
    ap.add_argument("--matches", nargs="+", default=["matches.json"],
                    help="with --worklist: match outputs in build/crossport/ to rank "
                         "(several donors merge into one ranked list; default: matches.json)")
    ap.add_argument("--refresh-reserved", action="store_true",
                    help="cache the function names reserved in OpenRAC issue #112")
    ap.add_argument("--triage", action="store_true",
                    help="keep only adaptable candidates (donor C exists, not "
                         "reserved in #112) into build/crossport/worklist_open.tsv")
    ap.add_argument("--find", metavar="FUNC", help="donor candidates for one RAC4 function")
    ap.add_argument("--donor-func", metavar="FUNC", help="reverse lookup for a donor function")
    ap.add_argument("--name", metavar="SYM", help="readable name of a donor symbol")
    args = ap.parse_args()
    if args.status:
        cmd_status(args)
    elif args.index:
        cmd_index(args)
    elif args.match:
        cmd_match(args)
        if args.worklist:
            cmd_worklist(args)
    elif args.refresh_reserved:
        cmd_refresh_reserved(args)
    elif args.worklist:
        cmd_worklist(args)
    elif args.triage:
        cmd_triage(args)
    elif args.find:
        cmd_find(args)
    elif args.donor_func:
        cmd_donor_func(args)
    elif args.name:
        cmd_name(args)
    else:
        ap.print_help()


if __name__ == "__main__":
    main()