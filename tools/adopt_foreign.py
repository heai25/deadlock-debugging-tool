#!/usr/bin/env python3
"""adopt_foreign.py: pull matched functions (and their fixes) out of a collaborator's
branch into this tree, one file at a time, without merging their whole history.

Scans a foreign git ref (a fork's branch, fetched or local) for function sources under
src/ plus support files under include/, and classifies every difference against the
local tree using each side's committed match map (config/<version>/map.tsv):

  same           identical blob on both sides                      -> nothing to do
  missing-local  foreign has the file, local tree does not         -> ADOPT
  theirs-match   both have it, foreign is an exact match,
                 local is not                                      -> ADOPT
  both-match     both are exact matches but the C differs          -> REVIEW (keep local)
  local-match    local is the exact match                          -> keep local
  neither-match  neither side's C builds to the disc               -> keep local (review)

With --apply, only the ADOPT paths are copied from the foreign ref into the working
tree (and --apply-include adds differing include/ headers). Nothing else is touched:
uncommitted work, local matches and review cases ride along untouched.

    python3 tools/adopt_foreign.py --foreign sternaljet/decomp/sternaljet-batch1
    python3 tools/adopt_foreign.py --foreign <ref> --local <ref>   # scan any two refs
    python3 tools/adopt_foreign.py --foreign <ref> --fetch         # refresh the ref first
    python3 tools/adopt_foreign.py --foreign <ref> --apply [--apply-include]
    python3 tools/adopt_foreign.py --foreign <ref> --report out.json

Exit status is 0 unless a git command fails; the report says what to do next.
"""
import argparse
import json
import subprocess
import sys
from collections import Counter
from pathlib import Path


def git(*a, check=True):
    r = subprocess.run(["git", *a], capture_output=True)
    if check and r.returncode != 0:
        sys.exit(f"git {' '.join(a)} failed: {r.stderr.decode(errors='replace').strip()}")
    return r.stdout


def blobs(ref):
    """path -> blob sha for one ref."""
    out = {}
    for line in git("ls-tree", "-r", ref).decode(errors="replace").splitlines():
        meta, _, path = line.partition("\t")
        out[path] = meta.split()[2]
    return out


def load_map(ref, ver):
    """source file -> match status from one side's committed map.tsv."""
    try:
        txt = git("show", f"{ref}:config/{ver}/map.tsv").decode(errors="replace")
    except SystemExit:
        return {}
    d = {}
    for line in txt.splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        cols = line.split("\t")
        if len(cols) >= 3:
            d.setdefault(cols[1], cols[2])
    return d


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--foreign", required=True, help="ref to scan (e.g. sternaljet/decomp/sternaljet-batch1)")
    ap.add_argument("--local", default="HEAD", help="ref of this tree (default HEAD)")
    ap.add_argument("--fetch", action="store_true", help="git fetch the foreign ref's remote first")
    ap.add_argument("--apply", action="store_true", help="copy ADOPT paths into the working tree")
    ap.add_argument("--apply-include", action="store_true", help="also copy differing include/ headers")
    ap.add_argument("--report", help="write the classification as JSON here")
    args = ap.parse_args()

    if args.fetch:
        remote = args.foreign.split("/")[0]
        git("fetch", remote)

    lb, fb = blobs(args.local), blobs(args.foreign)
    maps = {}
    for side, ref in (("local", args.local), ("foreign", args.foreign)):
        for ver in ("pal", "us"):
            maps[(side, ver)] = load_map(ref, ver)

    def status(side, path):
        vers = ["pal", "us"] if path.startswith("src/pal/") else ["us", "pal"]
        for v in vers:
            s = maps[(side, v)].get(path)
            if s:
                return s
        return None

    rows = []
    for path, fsha in sorted(fb.items()):
        if not path.startswith(("src/", "include/")):
            continue
        lsha = lb.get(path)
        if lsha == fsha:
            if path.startswith("src/"):
                rows.append((path, "same", None))
            continue
        if not path.startswith("src/"):  # include/ header differs
            rows.append((path, "header-differs", None))
            continue
        o, t = status("local", path), status("foreign", path)
        if lsha is None:
            rows.append((path, "missing-local", t))
        elif t == "match" and o != "match":
            rows.append((path, "theirs-match", f"local={o}"))
        elif o == "match" and t == "match":
            rows.append((path, "both-match", None))
        elif o == "match":
            rows.append((path, "local-match", f"foreign={t}"))
        else:
            rows.append((path, "neither-match", f"local={o}, foreign={t}"))

    adopt = [p for p, c, _ in rows if c in ("missing-local", "theirs-match")]
    review = [p for p, c, _ in rows if c in ("both-match", "neither-match")]
    headers = [p for p, c, _ in rows if c == "header-differs"]
    cats = Counter(c for _, c, _ in rows)

    print(f"foreign={args.foreign}  local={args.local}")
    for name, n in sorted(cats.items()):
        print(f"  {name}: {n}")
    if adopt:
        print("\nADOPT (foreign exact match, local not):")
        for p in adopt:
            print(f"  {p}")
    if review:
        print("\nREVIEW (match status unclear; local kept):")
        for p in review:
            print(f"  {p}")
    if headers:
        print("\ninclude/ headers that differ (taken with --apply-include):")
        for p in headers:
            print(f"  {p}")

    if args.apply:
        todo = adopt + (headers if args.apply_include else [])
        for path in todo:
            content = git("show", f"{args.foreign}:{path}")
            dest = Path(path)
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_bytes(content)
        print(f"\napplied {len(todo)} files from {args.foreign}")
        print("next: review with tools/try_func.py / the audit, then commit to your repo")
    elif adopt or headers:
        print("\n(dry run: re-run with --apply to copy the files above)")

    if args.report:
        Path(args.report).write_text(json.dumps(
            {"foreign": args.foreign, "local": args.local,
             "categories": dict(cats),
             "rows": [{"path": p, "class": c, "note": n} for p, c, n in rows]},
            indent=1), encoding="utf-8")
        print(f"wrote {args.report}")


if __name__ == "__main__":
    main()