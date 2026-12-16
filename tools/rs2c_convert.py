#!/usr/bin/env python3
"""Batch-convert clean Rust .rs to C99 via a local OpenAI-compatible LLM.

USE ONLY on clean, hand-written Rust (see SKILL.md). Generated recompiler
output (NickPlexus/ratchet-gladiator-native port/gen_gl/rec/*/src/lib.rs,
headed "do not edit by hand") is emulator-runtime code (Cpu, c.hand/c.poll/
c.slow/c.hw guards) -- the mapping prompt does not fit it and this will mangle
it. For those, keep Rust (cbindgen FFI) or use OpenRAC hostgen.

Speed:   splits each file into top-level items (column-0 fn/struct/enum/impl/
         ...), converts items in parallel (--workers), caches per-item results
         in a JSON sidecar so big inputs resume, retries transient LLM errors
         with exponential backoff.
Accuracy: per-item conversion (always fits context), strict C99 mapping prompt
         at temperature 0, clang -fsyntax-only gate (--check), a failed item
         never aborts the file.

Fixes vs. the pasted draft: added the missing `import argparse`; a real
--endpoint default; plus chunking / parallel / resume / retry / validation.
"""
import argparse
import hashlib
import json
import os
import re
import subprocess
import time
import urllib.error
import urllib.request
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

SYSTEM_PROMPT = """You are an expert systems programmer porting low-level Rust to clean C99 for OpenRAC.
Rules:
1. Map types strictly: i8->s8, u8->u8, i16->s16, u16->u16, i32->s32, u32->u32, i64->s64, u64->u64, f32->f32, f64->f64, usize->uintptr_t, isize->intptr_t, bool->bool. Rust &T -> const T*, &mut T -> T*.
2. Convert Rust structs/enums/unions into plain C typedef struct / typedef enum / typedef union. Drop Rust-only generics/traits you cannot represent; mark them /* TODO: ... */ rather than inventing C.
3. Option<T> -> nullable pointer (NULL check); Result<T,E> -> s32 status (0 = OK, <0 = error) with out-pointers.
4. Replace slice indexing and .copy_from_slice() with bounds-safe pointer arithmetic and memcpy/memset.
5. Keep function names and parameter order close to the Rust; C has no visibility, so drop pub/private.
6. Rust `use`/`mod` declarations and Rust-only attributes (#[]) have no C equivalent: omit them (map an obvious C-header use to #include).
7. If the input is emulator/recompiler runtime code (a Cpu-like context object, hand-written guards like c.hand/c.poll/c.slow/c.hw, interpreter control flow), STOP: output ONE C comment saying it is generated recompiler output, not clean Rust, and must not be machine-converted -- and nothing else.
8. Output ONLY valid C99 code inside a single ```c block - no explanations."""

# A top-level Rust item starts at column 0 (rustfmt style) with one of these.
_ITEM_KW = re.compile(
    r"^(?:pub(?:\([^)]*\))?\s+)?(?:default\s+)?"
    r"(?:unsafe\s+)?(?:extern\s+(?:\"[^\"]*\"\s+)?)?"
    r"(?:fn|struct|enum|union|trait|impl|type|const|static|mod|macro_rules!)\b")


def parse_items(text: str):
    """Split Rust source into top-level chunks. Each chunk runs from a
    column-0 item keyword to the next one (or EOF); leading preamble (header
    comments, `use`) becomes chunk 0. Returns list of (start_line, text)."""
    lines = text.splitlines(keepends=True)
    starts = [i for i, ln in enumerate(lines)
              if ln and not ln[0].isspace() and _ITEM_KW.match(ln)]
    chunks = []
    if not starts:
        return [(1, text)]
    if starts[0] > 0:
        chunks.append((1, "".join(lines[:starts[0]])))
    for s, start in enumerate(starts):
        end = starts[s + 1] if s + 1 < len(starts) else len(lines)
        chunks.append((start + 1, "".join(lines[start:end])))
    return chunks


def _hash(text: str) -> str:
    return hashlib.sha256(text.encode("utf-8")).hexdigest()[:32]


def call_llm(endpoint: str, model: str, rust_code: str, retries: int = 3) -> str:
    payload = {
        "model": model,
        "temperature": 0.0,
        "messages": [
            {"role": "system", "content": SYSTEM_PROMPT},
            {"role": "user",
             "content": f"Convert this Rust item to clean OpenRAC C99:\n\n```rust\n{rust_code}\n```"},
        ],
    }
    data = json.dumps(payload).encode("utf-8")
    last_err = None
    for attempt in range(retries):
        try:
            req = urllib.request.Request(endpoint, data=data,
                                         headers={"Content-Type": "application/json"})
            with urllib.request.urlopen(req, timeout=180) as resp:
                body = json.loads(resp.read().decode("utf-8"))
            text = body["choices"][0]["message"]["content"]
            if "```c" in text:
                text = text.split("```c", 1)[1].split("```", 1)[0]
            elif "```" in text:
                text = text.split("```", 1)[1].split("```", 1)[0]
            return text.strip() + "\n"
        except (urllib.error.URLError, KeyError, ValueError, OSError) as exc:
            last_err = exc
            if attempt < retries - 1:
                time.sleep(2 ** (attempt + 1))  # 2s, 4s
    raise RuntimeError(f"LLM call failed after {retries} attempts: {last_err}")


def convert_file(rs_file: Path, out_c: Path, endpoint: str, model: str,
                 workers: int, check: bool, force: bool) -> dict:
    cache_path = out_c.with_suffix(out_c.suffix + ".cache.json")
    cache = {}
    if cache_path.exists() and not force:
        try:
            cache = json.loads(cache_path.read_text(encoding="utf-8"))
        except (ValueError, OSError):
            cache = {}
    if out_c.exists() and cache and not force:
        # everything already converted
        return {"file": str(rs_file), "items": 0, "converted": 0, "cached": len(cache), "failed": 0}

    text = rs_file.read_text(encoding="utf-8", errors="ignore")
    chunks = parse_items(text)
    todo = [(ln, txt, _hash(txt)) for ln, txt in chunks if _hash(txt) not in cache]

    def work(item):
        ln, txt, h = item
        try:
            return h, call_llm(endpoint, model, txt), None
        except RuntimeError as exc:
            return h, f"/* ERROR: conversion failed: {exc} */\n", str(exc)

    failed = 0
    with ThreadPoolExecutor(max_workers=workers) as pool:
        for h, c_code, err in pool.map(work, todo):
            cache[h] = c_code
            if err:
                failed += 1

    # assemble in original order
    parts = [cache[_hash(txt)] for _ln, txt in chunks]
    out_c.parent.mkdir(parents=True, exist_ok=True)
    out_c.write_text("".join(parts), encoding="utf-8")
    cache_path.write_text(json.dumps(cache), encoding="utf-8")

    if check:
        res = subprocess.run(["clang", "-fsyntax-only", "-std=c99", str(out_c)],
                             capture_output=True, text=True)
        if res.returncode != 0:
            print(f"[!] syntax gate: {out_c}\n{res.stderr[:400]}")

    return {"file": str(rs_file), "items": len(chunks), "converted": len(todo),
            "cached": len(cache) - len(todo), "failed": failed}


def main():
    ap = argparse.ArgumentParser(
        description="Batch convert clean Rust .rs to C99 via a local LLM "
                    "(parallel + resume + clang gate). NOT for generated "
                    "recompiler output -- see SKILL.md.")
    ap.add_argument("input", type=Path, help="Input .rs file or directory")
    ap.add_argument("-o", "--out-dir", type=Path, default=Path("converted_c"),
                    help="Output directory")
    ap.add_argument("--endpoint", default="http://127.0.0.1:11434/v1/chat/completions",
                    help="OpenAI-compatible chat/completions URL (your local LLM server)")
    ap.add_argument("--model", default="qwen", help="Model name your server serves")
    ap.add_argument("-w", "--workers", type=int, default=min(8, max(4, os.cpu_count() or 4)),
                    help="Parallel LLM requests")
    ap.add_argument("--check", action="store_true", help="clang -fsyntax-only on each .c")
    ap.add_argument("--force", action="store_true", help="Ignore the resume cache")
    args = ap.parse_args()

    files = [args.input] if args.input.is_file() else sorted(args.input.rglob("*.rs"))
    args.out_dir.mkdir(parents=True, exist_ok=True)
    totals = {"items": 0, "converted": 0, "cached": 0, "failed": 0}
    for rs_file in files:
        rel = rs_file.name if args.input.is_file() else rs_file.relative_to(args.input)
        out_c = (args.out_dir / rel).with_suffix(".c")
        print(f"[*] {rs_file} -> {out_c}")
        r = convert_file(rs_file, out_c, args.endpoint, args.model,
                         args.workers, args.check, args.force)
        for k in totals:
            totals[k] += r[k]
        print(f"    items={r['items']} converted={r['converted']} "
              f"cached={r['cached']} failed={r['failed']}")
    print(f"[done] files={len(files)} items={totals['items']} "
          f"converted={totals['converted']} cached={totals['cached']} failed={totals['failed']}")


if __name__ == "__main__":
    main()