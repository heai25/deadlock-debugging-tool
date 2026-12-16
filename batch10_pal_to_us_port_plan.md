# Batch-10 plan: porting PAL-matched functions to the US build (two-AI split)

**Date:** 2026-12-16. **Scope:** the 3,230 functions that have matched C on the
PAL disc (`config/pal/map.tsv` status `match`, source files under `src/pal/`)
but whose US counterpart is **not** matched on main (`config/us/map.tsv` ≠
`match`). These are the "PAL-to-US conversions" the collaborator's batch-10
reservation refers to (their count of 292 is post-filtered against #112 / open
PRs / hdglifezach's repo, none of which is reachable from this machine; this
list is the superset we can derive). Probe of the 10 smallest showed identical
bytes at identical addresses on both discs, so most conversions are straight
ports; the rest need per-function fixes.

## The split (exactly half each)

| Agent | List file | Functions | Bytes |
|---|---|---|---|
| AI-A | `build/batch10_split/ai_a.tsv` | 1,615 | 477,624 |
| AI-B | `build/batch10_split/ai_b.tsv` | 1,615 | 475,200 |

Split is size-descending round-robin, so byte totals are near-equal and both
halves see the full mix of sizes/areas. Re-run `venv\Scripts\python.exe
build\batch10_split.py <input.tsv>` for any other list (e.g. the collaborator's
292 once it arrives). Columns: `name, source_file, size, place, status` — the
`status` column is each agent's working state (`staged` → `tried` →
`exact` / `dropped:<reason>`).

## Per-function loop

1. **Claim first** (AGENTS.md): `venv\Scripts\python.exe tools\claims.py claim
   <owner> <func>` — owner `ai-a` / `ai-b` (or the user's GitHub handles).
   `who` / `list` / `release` as needed. If the other owner holds it, skip.
2. **Stage the candidate**: copy the PAL C (`source_file` column) to
   `build/try/<func>/p1.c`. Candidates live ONLY in `build/try/<func>/`
   (AGENTS rule); never edit `src/` or repo scripts directly for trials.
3. **Catalogue row if missing**: `tools/layout.py` (used by try_func/audit/
   match_map) reads only root `config/functions.tsv` +
   `config/overlay_functions.tsv`. Many candidates are absent from the root
   resident catalogue (the US splat pass never listed them). Verify the function
   really sits at that address on the US disc (bytes in
   `baserom/SCUS_974.65.elf` / `baserom/us/main.elf`), then append one row to
   `config/functions.tsv` in the generated format `name<TAB>0xADDR<TAB>0xSIZE<TAB>
   segment` with segment `core_text` / `net_text` / `text` per the place's
   section. This is data repair, not a script edit; note it in the commit.
4. **Verify**: from the repo root run
   `venv\Scripts\python.exe tools\try_func.py <func> build/try/<func>/p1.c`
   (the candidate argument is resolved against CWD — passing the bare `p1.c`
   from the root fails with FileNotFoundError). Verdicts: `EXACT`,
   `BYTES n/size`, `SIZE ours X / retail Y` (never keep a SIZE), `COMPILE`.
5. **Before landing an EXACT**, read its calls and globals (try_func only masks
   relocated fields; a wrong callee can still pass).
6. **Land**: place the verified C as `src/<area>/<addr>.c` (`core_text`→
   `src/core`, `net_text`→`src/net`, else `src/game`), keeping the `src/pal/`
   copy (the PAL build still needs it). Update the row's `status` to `exact`.
7. **Commit in groups of ≥10 functions** (AGENTS rule), generated files
   (`config/us/map.tsv`, `progress/*`) only in the group's last commit; one
   open match PR per contributor; never commit game data, disasm or toolchain.
8. **Drop honestly**: after a real attempt, `SIZE` mismatches, functions whose
   US bytes differ wholesale (PAL-only region), or unresolvable COMPILE errors
   go to `dropped:<reason>` in the agent's tsv. Dropped ≠ failed silently.

## Coordination between the two agents

- One owner per function, enforced by `build/claims/` files + the tsv `status`.
- Neither agent touches the other's tsv or claims.
- Shared facts (catalogue-row additions, dropped reasons, surprises like
  address moves) get written into each agent's own log so a human can merge
  learnings; the claim files are the only shared mutable state.
- Periodically re-run `tools/audit_matches.py` (writes `build/matches.json`)
  to see the US-side match count move; do not run it per function (slow).

## Environment facts / traps found 2026-12-16

- Python: `venv\Scripts\python.exe` (py3.12 + splat/pyelftools/etc.). Bare
  `python` is the wrong interpreter for repo work.
- Shell for repo scripts: Git Bash `C:\Program Files\Git\bin\bash.exe`
  (try_func/cc.sh need bash; WSL stub `bash` on PATH breaks it).
- Retail US bytes: `baserom/SCUS_974.65.elf` (built from the verified loader);
  overlays via `private/overlays` (junction to `R:\ratchet-overlays\us`) or
  `$OVERLAYS`.
- `config/functions.tsv` was once truncated by an unfinished
  `gen_function_list.py` run (no `asm/nonmatchings/` on this box) and restored
  from HEAD; the 10 proof-batch rows for `func_003FDC90` … `func_00408430` were
  appended manually on 2026-12-16 and still need try_func verdicts.
- `progress.py --check` currently reports 350 coverage problems (map.tsv vs
  `src/` + `nonmatching/`); that is pre-existing and not caused by this work.
- Issue #112 (the reservation board AGENTS.md links) is 404/410 on GitHub —
  coordination stays local (`build/claims/`) until a live board exists.

## Progress snapshot command

```powershell
foreach ($t in @("ai_a","ai_b")) {
  $p = "build\batch10_split\$t.tsv"
  $s = Get-Content $p | Where-Object { $_ -and $_ -notmatch "^#" } | ForEach-Object { ($_ -split "`t")[4] }
  "$t : " + (($s | Group-Object | ForEach-Object { $_.Name + "=" + $_.Count }) -join "  ")
}
```

## Running the driver (tools/batch10_port.py)

Added 2026-12-16; lives in this repo ("the debugger" = heai25/deadlock-debugging-tool).
One agent per half:

```powershell
venv\Scripts\python.exe tools\batch10_port.py --half ai_a --owner ai-a [--limit N]
                                              [--commit] [--push] [--force]
```

- Per function it claims (`tools/claims.py`, skips functions another owner
  holds), stages `p1.c` from the PAL C into `build/try/<func>/`, verifies the
  function's bytes are identical on both discs before adding a root-catalogue
  row (`dropped:us-bytes-differ` otherwise), runs try_func, lands EXACT into
  `src/<area>/<addr>.c` under the LANDING lock, and keeps the `src/pal/` copy.
- Logs: `build/batch10_split/<half>_log.tsv` + status column in the half's tsv
  + `BATCH10_PROGRESS.md`. Compile logs land in `build/try/<func>/obj/*_p1.log`
  (not p1.log).
- `--commit` commits landed C + catalogue + progress md, but refuses below 10
  landed functions (AGENTS.md) unless `--force`. `--push` pushes this repo and
  copies summary + tsv + log into `heai25/rac4-workbench` `docs/batch10/` and
  pushes that too.
- **Standing user instruction (2026-12-16): no commits at all** — not until the
  user says so, or a significant finding is made. The ≥10 rule is waived, but
  `--commit`/`--push` stay opt-in and must not be run on agent initiative.
- Proof run 2026-12-16 (ai_a, limit 10): 1 EXACT landed (func_0014C810),
  3 dropped (us-bytes-differ), 6 COMPILE-failed on real per-function issues
  (e.g. `ps2eeas_nops … refusing to guess` mtc1-count mismatch in
  func_00133960) — those are the agents' fix backlog, not tool bugs.
- Verdicts come from cc.sh under an explicit Git Bash path plus in-process
  `compiled`/`compare` (try_func's own bash resolution mis-resolves on this box:
  the pwsh PATH has no Git bin, and in-process PATH rebuilds make MSYS pick the
  WSL stub or nothing). No PATH surgery in the tool.
- Overlay (`level_NN`) candidates are deferred `overlay-no-us-place`: PAL and US
  overlay ELFs lay out `.text` at different bases (0x4EF400 vs 0x4EEF00 for L00),
  so PAL-place bytes can't be compared against the US disc, and these functions
  are absent from the US overlay catalogue. Converting them needs a PAL→US
  crosswalk by normalised code hash (tools/retail.py style, the way
  split_overlays.py groups identical functions) — the next big item, not built.
- frontbin (`func_FB_*`) candidates are deferred `frontbin-tooling`: layout/
  try_func don't model frontbin ELFs (retail_elf would read the main image).

## Byte-for-byte derivation method

Goal per function: C that compiles through the tools/cc.sh pipeline to bytes
identical to the US retail bytes, after relocation masking and nop padding.

1. **Ground-truth bytes.** US: `layout.retail_bytes(name)` (baseroom
   `SCUS_974.65.elf`, or the level's overlay ELF for `func_L*` names). PAL:
   `baserom/pal/main.elf` or `baserom/pal/levels/NN_*.elf` at the place address.
2. **Disassemble both sides.** US retail and PAL code through rabbitizer (the
   same pass `try_func --diff` uses) or objdump; compare instruction by
   instruction, delay slots included.
3. **Normalise the comparison.** `retail.fields(code, masks, start)` masks the
   fields the linker relocates (absolute addresses/offsets), and the linker pads
   functions to 8 bytes with nops (`try_func.compare` trims up to 12 trailing
   nop bytes). Differences that are only masked fields or trailing padding are
   not mismatches — never "fix" them.
4. **Structure before constants.** Branches/delay slots and loop bounds give
   control flow; `jal` targets give callees; `lui`+`addi` pairs give global/sdata
   references; stack offsets and register lifetimes give locals. Derive the C
   shape from that structure first, constants last.
5. **Candidate C rules** (AGENTS): plain C only — no register pins, no inline
   asm except `include/vu0.h` helpers, no barriers, no `volatile`, no `#define`
   aliases, no hardcoded addresses; names by address only. Candidates live in
   `build/try/<func>/pN.c`; a `/* cflags: ... */` first line applies profile
   flags when the function needs them.
6. **Iterate on diffs.** `try_func <func> build/try/<func>/pN.c --diff` prints,
   per differing word: offset, our disassembly, retail disassembly. BYTES class:
   fix exactly those words (constants, offsets, branch targets). SIZE class: the
   body shape is wrong — restructure (inline/outlining, loop form) until the
   compiled size matches, then fix bytes. Never keep a SIZE mismatch.
7. **COMPILE refusals** (`ps2eeas_nops`: mtc1/bc1 count mismatch, GNU-as branch
   padding) mean the generated code *shape* is wrong, not the constants — adjust
   C so the assembler's expansions match (often FP compares or loop padding).

## Checking (verification ladder)

- Per function: `try_func` EXACT is the only landing gate. Before landing an
  EXACT, read its calls and globals — masking can hide a wrong callee/global.
- Coordination: `tools/claims.py claim OWNER func` before work; LANDING lock
  around any `src/` write; leave claims in place once matched.
- Batch: `tools/audit_matches.py` (writes `build/matches.json`), then
  `tools/progress.py --write` for the report; `match_map.py --write` only after
  the coverage rebuild (`tools/build.sh` + libgcc/libm builds).
- Commits: standing user rule — only on the user's word or a significant
  finding; then ≥10 functions per commit, generated files in the last commit,
  one open match PR per contributor.

## Blocked functions: escalate to Google AI (Gemini)

Escalate when: three try_func iterations with no verdict movement; a SIZE class
whose structural cause is unclear; a ps2eeas refusal that resists two C tweaks;
or a discovery class (us-no-place / overlay crosswalk).

Hand Gemini a context package: function name, address, size, program (main /
frontbin / overlay id); verdict history from `runs.log` plus the last `--diff`
output (differing words with both disassemblies); the PAL C source and PAL
retail disassembly; the US retail disassembly (the ground-truth shape); and the
related symbols the C references (callees, globals, catalogue rows). Ask for a
C restructure or constant fixes — or, for discovery classes, where the
normalised US code likely lives.

Re-entry: Gemini output is an untrusted candidate. Stage it as
`build/try/<func>/pN.c`, run try_func, land only on EXACT after reading calls
and globals. Log the escalation in `<half>_log.tsv` (kind `escalated`) so the
two AIs don't duplicate the same blocked function. Byte comparison stays the
sole authority; external AI advice never lands unverified.

## Per-class playbook (current backlog)

- `tried:BYTES` (49): diff-word fixes — cheapest wins, do first.
- `tried:SIZE` (204): restructure to match body size; escalate unclear shapes.
- `deferred:us-no-place` (829): discovery — scan the US image for a
  normalised-code match (retail.py normalisation, the way split_overlays.py
  groups identical functions); once the US address is found, correct the place
  and re-run the driver.
- `deferred:overlay-no-us-place` (2,082): PAL→US overlay crosswalk by
  normalised code hash; then same discovery path as us-no-place.
- `deferred:frontbin-tooling` (3): needs frontbin ELF modelling in
  layout/retail — a repo-tooling gap, not a matching job.