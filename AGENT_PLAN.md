# Master AI Agent Execution Plan (Strata AI / Qwen 35B-A3B)

Governs how the agent discovers functions, decodes PS2 R5900 instructions,
inspects PS2 GS textures, verifies byte-matching, and batches PRs for
`heai25` or any machine contributor. Tooling lives in
`tools/decomp_agent_tool.py` (CLI), `tools/rac4_mcp_server.py` (MCP, 7 tools)
and `tools/install_decomp_agent.py` (bootstrap).

## Phase 1: Environment & contributor identity guardrails

1. Identity isolation: never hardcode usernames or paths; read the active
   machine's git identity (repo local, global, OS user). `heai25` only when
   explicitly selected.
2. PR branch isolation: never commit match work directly to `main`/`master`;
   commits land on `batch/<contributor>-<YYYYMMDD-HHMM>`.
3. Cross-process sync: staged matches coordinate through
   `.decomp_claims.json` (protected by `.decomp_claims.lock`) so the OpenRAC
   ImGui overlay and Strata's MCP chat share the same 10-function commit queue.
   Local checkout claims additionally use `tools/claims.py`.

## Phase 2: Autonomous function decompilation loop

Per target function:

1. Discover: `rac4_discover_unmatched(max_bytes=256)` — smallest unmatched
   `.s` in `nonmatching/` first; `--discover-c` adds `.c` near-misses.
2. Decode & contextualize: `rac4_decode_function` — R5900 disassembly (objdump
   or spimdisasm fallback for raw `.word`), symbols resolved from
   `symbol_addrs.txt` / `config/symbol_addrs.txt`, m2c baseline when present,
   ±120-line local C context.
3. Draft clean C in OpenRAC/Insomniac style (s32/u32/f32/void*); PS2 EABI
   `$a0-$a3` + `$t0-$t3` for the first eight integer args; `slti` + `movz` for
   conditional returns.
4. Verify byte-for-byte: `rac4_verify_c_candidate` — compiles with the repo
   toolchain and compares retail bytes via `tools/try_func.py`.
5. Refine on diff, max 6 iterations: stack frame size, register order,
   s32/u32 (`addu` vs `daddu`), float vs double, branch polarity.
6. Promote & batch commit: `rac4_promote_and_commit` strips `INCLUDE_ASM`,
   deletes the stub, and commits every 10 staged matches (3 commits / ~30+
   functions per PR; generated files once, in the last commit).

## Phase 3: PS2 GS / bindless texture diagnostics loop

1. Scan: `rac4_scan_textures` audits texture/CLUT symbol entries and flags
   `NULL_HANDLE_WARN` callsites (`SCE_GS_SET_TEX0`, BindlessTex, TextureHeader).
2. Decode & unswizzle: `rac4_decode_ps2_texture` (PSMCT32, PSMT8 with CSM1 CLUT
   unswizzle, PSMT4) writes a PPM preview before struct definitions are written.

## Struct & offset inspector

`rac4_lookup_struct` / `--lookup-struct <name|0xOFF>` searches
`include/**/*.h` structs by name or byte offset (best-effort layout: 4-byte
alignment cap, unknown scalars/pointers = 4 bytes). Also exposed in the Rac4
Workbench Agent tab.

## Repo hygiene

- Never commit game data, disassembly, build output or proprietary tools.
- Claims/locks, tex previews and pycache are gitignored.
- One open match PR per contributor; clustered commits of 10+ functions.

## Grounded fact sheet (decode / prompt contract)

`decode_s_file()` and `--inspect-func` build a grounded fact sheet that every
agent prompt must use deterministically:

1. **Compiler profile** (`compiler_profile`): respect @ee296 vs SN ProDG
   idioms; do not alter compiler markers unless proven required.
2. **Caller signatures** (`caller_signatures`): infer exact parameter and
   return types from matched C callers and `$a0-$a3` / `$t0-$t3` call-site
   setup.
3. **.rodata constants** (`rodata_constants`): use the exact IEEE-754 float
   fractions (1.0f / 60.0f, 0.5f, M_PI) and decoded ASCII strings rather than
   rounded decimals.
4. **Jump tables** (`jump_tables`): whenever non-empty, emit a structured
   switch with the exact case_count (0 .. N-1).
5. **Structs & exemplars** (`inferred_structs` + `matched_exemplars`): cast
   pointer arguments to the highest-scoring struct and mirror the struct
   member syntax from the matched exemplars.
6. **Diff classifier** (`classify_mips_diff`): on any retry, apply the exact
   ee-gcc stack, register-order, width (s32/u32) or branch-polarity
   transformation it returns from the diff listing.7. **Beam search (best-of-N)**: retries always mutate the highest-scoring
   draft seen so far, scored by (matched_words, -penalty) from
   `score_diff_output`. A regressing iteration never becomes the base for
   the next one.
8. **SIZE-gap triage** (`inline_hints`): when the fact sheet lists inline
   hints (VU0 macro blocks, inlined normalize/divide, constant-division
   strength reduction, leaf bodies over 45 instructions with zero `jal`,
   repeated instruction blocks), treat them as inlined helpers or unrolled
   constant-trip loops before assuming a missing branch.
9. **Deterministic pre-verify normalization**: every candidate passes
   `normalize_c_candidate` (INCLUDE_ASM strip, repo typedef mapping,
   auto-extern for undeclared statement-position jal targets, optional host
   gcc syntax gate) before try_func runs, so iterations are spent on real
   diffs, not trivia. Unmatched functions land their beam best in
   `nonmatching/` with the verdict header per docs/contributing/
   nonmatching.md; the queue is grouped by translation unit (same target .c
   consecutively) to keep the server KV cache hot.
