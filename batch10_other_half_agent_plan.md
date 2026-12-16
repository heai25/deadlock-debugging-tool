# Batch-10 agent plan — the other half (ai_b)

Scope: `build/batch10_split/ai_b.tsv` only. Owner string for claims: `ai-b`.
Never edit `ai_a.tsv` rows; coordinate solely through each row's status column.
Every landing is EXACT-only, verified against the US disc bytes, and committed
only to the heai25 repos (never OpenRAC or any upstream).

## 0. Current state (measured 2026-12-16)

| status | count | meaning |
|---|---|---|
| exact | 576 | landed, byte-verified |
| deferred:overlay-no-us-place | 500 | verdicts already known in `build/overlay_verdicts.tsv` (BYTES/SIZE/NOSRC/COMPILE mix) |
| tried:COMPILE | 98 | ps2eeas/compiler refusals |
| deferred:us-no-place | 405 | no US place; some resolved by `build/crosswalk_deferred.tsv` |
| deferred:interior-confirmed | 22 | confirmed interior snippets (parent+delta in `build/interior_align.tsv`) |
| tried:SIZE | 9 | length mismatch under the file's own profile |
| deferred:frontbin-tooling | 2 | blocked on frontbin tooling |
| skipped:* | 3 | held by other owners / pal-noc |

## 1. Step 0 — data hygiene before work

1. Split the 500 `deferred:overlay-no-us-place` rows using `build/overlay_verdicts.tsv`:
   EXACT rows are already landed; relabel the rest to `deferred:overlay-bytes`,
   `deferred:overlay-size`, `deferred:overlay-nosrc`, `tried:COMPILE` per verdict so
   each class can be worked independently.
2. For `deferred:us-no-place` rows that appear in `build/crosswalk_deferred.tsv` with a
   resolved US address, re-verify under the file's marker profile (see loop 2) instead of
   leaving them deferred; unresolved rows stay deferred (suspected PAL-only).
3. Keep `deferred:interior-confirmed` rows untouched except for modeling (loop 5).

## 2. Work loops

**Loop 1 — tried:SIZE (9) and overlay BYTES.** Diff ours vs retail with
`build/diff_one.py <func>` (or `try_func.compiled` + `tf.diff_lines` for existing objs).
Patterns seen: instruction-order swaps (fix by reordering statements), extra/missing tail
blocks (fix loop peel or early-return structure), register-allocation shapes (usually
profile-bound: confirm the file's marker compiles under `EE296_WSL_DISTRO=Ubuntu-22.04`).
Land only on EXACT.

**Loop 2 — crosswalk-resolved, not yet EXACT.** Compile the staged PAL C under its marker
profile, masked-compare at the resolved US address (`build/verify_masked115.py` pattern).
If the name's address != resolved address, the name is wrong: rename only after the bytes
verify, and keep the old name as an alias row if the repo convention requires.

**Loop 3 — tried:COMPILE (98).** First confirm the marker profile is valid and routable
(`@ee296` needs `EE296_WSL_DISTRO=Ubuntu-22.04`; `@ee29-01`, `@ee32-*` likewise). Then read
the ps2eeas rejection (nop padding / literal pool / DIV) and adjust C structure. Shapes that
resist two attempts go to escalation (section 6).

**Loop 4 — deferred:overlay-nosrc.** No PAL C exists: decompile from scratch. Read the US
overlay retail bytes from `private/overlays/levels/<dir>/overlay.elf` at the place in
`config/overlay_functions.tsv`, write plain C, verify EXACT under the profile, land with the
overlay catalog row. This is the slowest class; take them smallest-first.

**Loop 5 — deferred:interior-confirmed (22).** Do NOT land standalone. Each snippet belongs
inside a parent function (parent + instruction delta in `build/interior_align.tsv`). Model:
when the parent is ported or reconstructed, merge the snippet at the delta; record the
pairing in the parent's file comment. Interior snippets keep their `interior-confirmed`
status until merged.

## 3. Verification ladder (per function)

1. Compile under the file's own `/* cflags: */` marker (WSL distro env set).
2. Masked compare vs retail at the catalog/resolved place (`try_func.compare`).
3. EXACT → land: copy C to `src/<area>/<addr>.c` (overlays: `src/overlays/<dir>/<addr>.c`),
   build obj into `build/obj` with the repo naming (`<area>_<addr>.o`,
   `overlays_<dir>_<func>.o`), catalog row if missing, tsv status `exact`, log line.
4. Never land on BYTES/SIZE/COMPILE; never edit repo scripts; no register pins, inline asm,
   barriers, volatile, #define aliases or hardcoded addresses; names by address only.

## 4. Claims and concurrency

`tools/claims.py claim ai-b <func>` before writing any src file; release on match or on
abandon. Never touch rows owned by `heai25` or `pal-noc`.

## 5. Progress, regen, commits

- After ANY `match_map --write`, run `build/restore_matches.py` then `progress.py --write`
  (the driver does this automatically; manual regens must not skip it — full regen drops
  the restored #112-batch match rows and the bars lose found functions).
- Commit gate: user's word only; heai25 repos only; >=10 functions per commit or `--force`;
  refresh the workbench mirror (`docs/batch10/`) on push.
- Update `BATCH10_PROGRESS.md` via driver runs; append per-function verdicts to
  `build/batch10_split/ai_b_log.tsv`.

## 6. Escalation (Google AI / Gemini)

Trigger after two failed structural attempts on one function. Prompt must carry: the exact
retail disassembly window (ours vs retail words), the current C, the marker profile, the
verdict class, and the specific question (shape/flag/modeling). Record the answer and the
applied change in `build/gemini_notes/<func>.md`. Untrusted re-entry: any suggested C goes
through the same verify ladder before landing.

## 7. Environment quirks (bit me so you don't have to)

- `EE296_WSL_DISTRO=Ubuntu-22.04` (and `EE32_040921_WSL_DISTRO`) — the scripts'
  `docker-desktop` default does not exist on this host; without it every profile compile
  dies in the WSL stub.
- Prepend `C:\Program Files\Git\bin` to PATH in the calling shell before cc.sh.
- Write files with UTF-8 **no BOM** (`[System.IO.File]::WriteAllText(path, text,
  (New-Object System.Text.UTF8Encoding($false)))`); a BOM breaks cc.sh parsing.
- `layout.catalogue()` is lru-cached: `cache_clear()` after appending catalog rows mid-run.
- `build/obj` is additive: never run `tools/build.sh` (it `rm -rf build/obj`) while any
  verify/land pipeline is running.
- pwsh: `-notmatch` not `-not match`; quote `-Wa,-G0`; `.NET` CWD != PowerShell location.

## 8. Definition of done

A class is done when every row is `exact`, `interior-confirmed` (modeled), or an explicit
`blocked:<reason>` (toolchain/PAL-only) with a log line; both reports regenerated; bars
consistent with the map; commits pushed to heai25.