# Rac4 Workbench — handoff plan

**For:** the next AI working on this. **Project:** `Rac4 Workbench`, a desktop GUI
front end for the Ratchet: Deadlocked decompilation (`OpenRAC/rac4-decomp`).
**Style reference:** the Kirikae Debugger (`C:\Users\irish\Desktop\strata-ai\kirikae-debugger`).

This document records where the work stands and what is left, so a fresh session
can pick it up without re-deriving anything.

---

## 1. What this tool is

One desktop window (Rust + `eframe`/`egui` 0.31) that drives the repo's own
matching tooling — `tools/wave.py`, `tools/try_func.py`, `tools/claims.py`,
`tools/progress.py`, `tools/levels.py`, `tools/match_map.py`,
`tools/auto_structs.py`, `tools/nonmatching.py` — plus setup/build commands.

Hard rules it respects (from the repo's `AGENTS.md` / `docs/agents/worker.md`):

- It **never edits the repo's scripts** and **never commits** anything.
- Candidate C files are written **only** to `build/try/<func>/`.
- Matching work follows: one open match PR per contributor, ≥10 functions per
  commit, generated files only in the last commit, no game data / disassembly /
  proprietary toolchain committed.
- Plain C only in candidates: no register pins, no inline asm (except the
  `include/vu0.h` helpers), no barriers, no `volatile`, no `#define` aliases,
  no hardcoded addresses. Names by address only. Budget enforced by `BUDGET`.

## 2. Where the code lives

- **App:** `C:\Users\irish\Desktop\strata-ai\rac4-workbench\`
  - `Cargo.toml` — deps: `eframe = "0.31"`, `rfd = "0.15"`, `serde`, `serde_json`.
    Release profile: `opt-level=3`, `lto="thin"`, `strip=true`.
  - `src/main.rs` — the `App`, all 8 tabs, the job-runner wiring, helpers.
  - `src/settings.rs` — persisted settings (`%APPDATA%\rac4-workbench\settings.json`).
  - `src/jobs.rs` — process launch, colour-coded log buffer, kill/running checks.
  - `src/repo.rs` — parses the repo catalogues, match map, claims, waves, try
    folders, level table, and `progress/report.json`; full SHA-1 (no deps).
  - `src/audit.rs` — portability scan, patch dry-run, extract audit.
  - `src/toolkit.rs` — the tools-switches table: each rac4 tool with its enable
    switch and flag/option switches (only rac4 tools; no Kirikae debug tooling).
    The side panel reads it and persists flips in `Settings.tool_sw`.
  - `Launch Rac4 Workbench.cmd`, `install.ps1`, `README.md`.
- **Target repo:** `C:\Users\irish\OneDrive\Desktop\ratchet-deadlock-port`
  (this is the `rac4-decomp` checkout; not a git repo in this snapshot).

## 3. Current state — DONE

- All five source modules compile; `cargo build --release` is clean (warnings only).
- `target\release\rac4-workbench.exe` builds (~6.2 MB) and **launches** — smoke
  test confirmed the window opens with title "Rac4 Workbench" and stays running;
  the Ghidra tab was verified to render.
- Tabs implemented: **Setup & build, Progress, Functions, Levels, Try, Waves,
  Claims, Checks, Ghidra, Console.**
- **Levels tab** (level mapping): lists all 47 Ratchet: Deadlocked levels with
  per-level ELF path, directory, size, function count and matched-vs-open
  stats (from `config/overlay_functions.tsv` + the dumped level ELFs), plus a
  rescan button and a total line. Verified rendering via launch screenshot:
  "47 levels · functions 52831 matched / 290099 total (237268 open)", rows
  L14 campaign/14_ghost_station … multiplayer/46_temple_of_dark.
- **Levels drill-down**: each level row has a `list` button that shows every
  function discovered for it (paged, filterable) from `Settings.sweep_dir`
  (default `C:\Users\irish\rac4_iso\func_inventory`). Primary source:
  `inventory_<ver>_levels.tsv`, written by `C:\Users\irish\rac4_iso\level_inventory.py`,
  which drives the repo's own proven discovery rules (`tools/inventory.py`
  Section/entries) over every level ELF — PAL: 14 distinct programs, 346,099
  rows over the 47 levels, ~99.4% of each `.text` covered (L01: 8,232 funcs).
  Verified for all 47: no coverage gaps; the residual ~0.55% of `.text` is
  zero/fill padding (L01's 17,244 gap bytes contain 0 code words). The Levels
  tab header also shows the discovered total (`lv_disc`). The level table's
  per-level funcs/open now use the full inventory as denominator (matched =
  inventory functions that already have a `.c` in `src/overlays`), so the tab
  carries the entire level, not just the US-list subset. `matched` comes from
  the repo's match map (`config/<ver>/map.tsv`, status `match`, places
  `level_NN:.text:addr:size`) — the authoritative "C builds to this disc"
  signal (PAL: 6,529 of 346,099 matched; L00 41.7% thanks to shared funcs).
  An earlier stem-address intersection gave a bogus 128 because the C names
  are US addresses while the inventory is PAL.
  Fallback: the Ghidra clean sweep `functions_<nn>_<name>.clean.tsv` from
  `clean_sweep.py` (drops bss-junk and >64KB runaway bodies; `sweep_report.tsv`
  has per-level coverage). Note: the repo's `config/overlay_functions.tsv` is
  **US**-based (docs/build/levels.md), which is why ~410 addresses per level
  are absent from the PAL ELFs — a version difference, not a discovery miss.
- Side panel (Kirikae-style, design only — **no Kirikae debug tooling**):
  - **Game** — folder picker that scans for the Deadlocked binaries
    (`SCUS_974.65.elf/.iso`, PAL `SCES_532.85.*`, any built `.elf`) with a
    dropdown + Browse; the pick is persisted (`game_dir` / `game_selected`).
  - **Tools** — a switch per rac4 tool (try_func, wave, progress, build, levels,
    claims, match_map, auto_structs): enable/disable toggle, flag/option switches
    (`--diff`, `--no-budget`, `--arm`, `--queue`, `--main`, `--near`, count,
    budget, JOBS), a ▶ run button that uses the current flags, a filter box,
    "All off", and an "N tool(s) on" count. Flips persist in `tool_sw`.
  - **Repository / Now** — repo/python/bash paths, owner, version, JOBS, budget,
    wave count/claim, size limits, overlays, extra env; running jobs, rescan,
    refresh, disc SHA-1.
- Console: incremental filtered log index, follow, clear/save/copy, kill, and a
  PowerShell copy-line for the last command.
- **Ghidra tab** (function discovery): picks a Ghidra install (auto-detected;
  12.2 here) + an ELF (defaults to `baserom/<version>/main.elf`, falling back to
  the other version), then runs Ghidra headless **through PyGhidra**
  (`<venv python> -m pyghidra.ghidra_launch --install-dir <ghidra>
  ghidra.app.util.headless.AnalyzeHeadless <proj> rac4 -import <elf>
  -postScript <script>`). A bundled postScript (`GHIDRA_DUMP_PY`, also saved at
  `C:\Users\irish\rac4_iso\rac4_dump_functions.py`) dumps every function's
  name + start/end/size to a TSV; poll() loads it into a filterable table with
  Export TSV. Work files under `%LOCALAPPDATA%\rac4-workbench\ghidra\`.
  - **Why PyGhidra:** bare `analyzeHeadless.bat` has neither a JS engine
    ("Missing plugin") nor Python ("not started with PyGhidra"). PyGhidra needs
    Python 3.9–3.13 + `pyghidra` + `JPype1`; the repo `venv` (3.12) now has them
    (installed offline from Ghidra's bundled `pypkg/dist` wheels). Address size
    uses `hi.getOffset() - lo.getOffset() + 1` (GenericAddress has no
    `distanceTo`). Verified: `main.elf` → **6,678 functions**.
- **Disc → ELF workflow (done for PAL):** the user's dump was
  `Ratchet - Gladiator (Europe Australia).chd` (PAL, `SCES_532.85`). `chdman
  extracthd` (MAME 0.289, installed via winget to `C:\Users\irish\mame`) gives a
  **2448-byte-frame** raw image; `levels.py` wants **2048** (`SECTOR=0x800`).
  ISO9660 sector N sits at frame N offset 0 (PVD frame 16, terminator 17, root
  dir LBA 261 with `SYSTEM.CNF`/`SCES_532.85`/`IOPRP30`), so a strided copy
  (first 2048 of each 2448 frame → `C:\Users\irish\rac4_iso\SCES_532.85.iso2048`)
  fixes it; then `levels.py --version pal dump --iso <that>` wrote
  `baserom\pal\{SCES_532.85, main.elf, frontbin.elf}` + 47 level ELFs.
- Launcher, `install.ps1` (Desktop + Start Menu shortcuts), and README written.

## 4. Remaining work — TODO

1. **End-to-end smoke test against the real repo.** The app was only verified to
   launch, not to actually run a repo command. Verify at least:
   - Functions tab populates from `config/functions.tsv` + `overlay_functions.tsv`.
   - Progress tab reads `progress/report.json` (currently 23.36% code / 57.34%
     functions; see §6).
   - Try tab runs `tools/try_func.py` and shows the verdict from `runs.log`.
   - Console shows colour-coded output and the exit line.
2. **Prerequisites — DONE except the disc.** As of 2026-12-09 the environment is
   set up (internet was down earlier, now back):
   - **Python 3.12.10** installed per-user at
     `C:\Users\irish\AppData\Local\Programs\Python\Python312\python.exe` (a 3.12.8
     also pre-exists under the `pythoncore-3.12-64` layout; `py -3.12` picks that one).
   - **`venv\`** built on 3.12.10 with all pinned packages installed and importing
     (`splat`←splat64, spimdisasm, rabbitizer, n64img, pygfxd, crunch64, pyelftools,
     pyyaml, tqdm). `pygfxd` has a **cp312-only** wheel — 3.15 would NOT work.
   - **`toolchain\sn-prodg-3.01`** (SN GCC 2.95.3 `ee-gcc2953.exe`) and
     **`toolchain\sn-prodg-24`** cloned.
   - **`tools\ext\m2c`** and **`tools\ext\asm-differ`** cloned (asm-differ entry is
     `diff.py`).
   - **`private\newlib`** + **`private\include\stddef.h`** via `tools\get_newlib.sh`
     (the partial-clone checkout needed one retry to fetch blobs from sourceware).
   - **Still missing, needs the user's disc:** `baserom\SCUS_974.65` (dump it; SHA-1
     `aa91b1c3b9b1a244320c47580b77342ef9856e95`), then `bash tools\setup_asm.sh` to
     generate `asm\`, and the level overlays via `wrenchbuild unpack` (chaoticgd/wrench).
     Until the ISO is in `baserom\`, `setup_asm.sh` / `levels.py dump` / `progress.py`
     (full run) can't complete — they read the retail image.
3. **Docker builds unavailable.** The daemon is unreachable
   (`dockerDesktopLinuxEngine`), so `tools/docker/run.sh` container builds fail.
   On Windows `try_func.py` uses Git Bash natively (`in_container()` is true on
   `nt`), so candidate compiles can still work via Git Bash.
4. **Workbench setup-button URLs were wrong** (they pointed at `OpenRAC/toolchain-*`,
   `mmecc2/m2c`, `zixture2/asm-differ`). **Fixed** to the repo's documented mirrors
   (`AngheloAlf/*`, `matt-kempster/m2c`, `simonlindholm/asm-differ`) and rebuilt.
5. **Optional polish:** icons, window-state persistence, a "recent functions"
   quick-open, and keyboard shortcuts.

## 5. Exact command shapes the GUI invokes (verified from the repo)

- `tools/wave.py plan NAME [funcs...] [--queue] [--main] [--level NN] [--count 10] [--budget 6] [--min-size 0] [--max-size 400] [--near] [--near-max F]`
- `tools/wave.py claim WAVE ID --count N` · `status NAME` · `land NAME [--reject ...] [--dry-run]` · `stage [funcs...] [--max F]`
- `venv/bin/python tools/try_func.py FUNC pN.c [--diff] [--no-budget] [--arm=NAME]` (work dir `build/try/<func>/`, arms in `build/try/<func>/NAME/`)
- `tools/claims.py claim|release|who OWNER [funcs]` · `list` · `lock OWNER` / `unlock OWNER`
- `tools/progress.py [--version us|pal] [--write] [--check]`
- `tools/levels.py [--version us|pal] dump|config|check` (`--iso PATH`)
- `tools/match_map.py [--version us|pal] --write|--check|--update-native`
- `tools/auto_structs.py prepare [CLASS] [N] | check | adopt`
- `tools/nonmatching.py readme | stage func=path "VERDICT" | drop func`

Verdicts: `EXACT`, `BYTES n/size`, `SIZE ours X / retail Y`, `COMPILE failed`,
`COMPILE (name not defined)`. Runs append to `build/try/<func>/runs.log` as
`"<cand> <verdict>"`; the compile log is copied to `log.txt`.

Env vars the repo tooling reads: `OVERLAYS` (default `private/overlays`),
`RAC_VERSION` (us), `WINEDEBUG=-all`, `JOBS`, `TMPDIR`,
`EE29_01_ROOT`/`EE296_ROOT`/`EE32_040921_ROOT` (+ `*_WSL_DISTRO`),
`RAC4_CC_TMPDIR`, `LIBM_INC`, `LIBM_SRC`, `LIBM_FLAGS`, `PYTHON`, `EXTRA`,
`RAC4_TEST_BASH`.

## 6. Environment facts (verified)

- **Internet was down earlier on 2026-12-09 but is now back** (python.org and
  github.com return HTTP 200). Everything fetchable has been fetched (see §4 item 2).
- Windows; shell is PowerShell. Rust 1.100.1, cargo at `C:\Users\irish\.cargo\bin\cargo.exe`.
- **Python 3.12.10 installed** per-user at
  `C:\Users\irish\AppData\Local\Programs\Python\Python312\python.exe` (this is what
  `venv\` is built on). A **3.12.8** also pre-exists under the newer `pythoncore-3.12-64`
  layout (`C:\Users\irish\AppData\Local\Python\pythoncore-3.12-64\python.exe`); the
  `py -3.12` launcher resolves to that one. Both are 3.12 and work. The old default
  **3.15.2** (`Programs\Python\Python315`) is **too new** for the pinned packages —
  `pygfxd` ships a cp312-only wheel, and splat64/spimdisasm/rabbitizer predate 3.13+.
  Use `venv\Scripts\python.exe` (or `py -3.12`), never bare `python` for repo work.
- Git Bash: `C:\Program Files\Git\bin\bash.exe` (GNU bash 5.3.15). `bash` on PATH is the WSL stub — use the Git Bash path.
- Docker CLI 29.9.3 present, daemon unreachable.
- Disc SHA-1 expected: `aa91b1c3b9b1a244320c47580b77342ef9856e95` (`baserom/SCUS_974.65.iso`).
- Progress snapshot: `progress/report.json` v2 — `matched_code_percent` 23.356,
  `total_code` 5,781,688; `matched_functions` 10,436 / 18,201 (57.34%).
- Row counts: `config/functions.tsv` 8021 data rows; `config/overlay_functions.tsv`
  10851; `config/us/map.tsv` 13608.
- Correct clone URLs (from the repo's own `docs/build/toolchain.md` and `README.md`;
  the workbench's Setup buttons now use these):
  - `toolchain/sn-prodg-3.01` ← `https://github.com/AngheloAlf/SN-Systems-ProDG_for_PS2_3.01`
  - `toolchain/sn-prodg-24` ← `https://github.com/AngheloAlf/sce_ps2_sdk_24`
  - `tools/ext/m2c` ← `https://github.com/matt-kempster/m2c`
  - `tools/ext/asm-differ` ← `https://github.com/simonlindholm/asm-differ`

## 7. Do NOT

- Do not implement the OpenRAC-side items from `openrac_rac4_debug_build_plan.md`
  (`games/rac4/host/tools.c`, overlay tabs, extractor validator, SDK plugins,
  `tools/sync_rac4_decomp.py`) — those paths do not exist in this checkout.
- Do not commit game data, disassembly, build output, or proprietary tools.
- Do not modify the repo's `tools/` scripts; the GUI drives them, it does not edit them.

## 8. How to build / run

```powershell
cd C:\Users\irish\Desktop\strata-ai\rac4-workbench
cargo build --release          # or double-click "Launch Rac4 Workbench.cmd"
# install Desktop + Start Menu shortcuts:
powershell -ExecutionPolicy Bypass -File install.ps1
```

Settings persist in `%APPDATA%\rac4-workbench\settings.json`; run logs go to
`%LOCALAPPDATA%\rac4-workbench\runs\runs-<unix>.log` when "save every run" is on.

## 9. OpenRAC native port — `rac4-pal` module (in progress, updated 2026-12-10)

Separate track from the GUI above: building **Ratchet: Deadlocked PAL (SCES_532.85)
as a native PC port** with OpenRAC (`C:\Users\irish\Desktop\strata-ai\OpenRAC`),
module at `OpenRAC\port\game\rac4-pal`. Not the decomp+PCSX2 route.

**Done:**

- Toolchain verified: Clang 22.1.8 (`C:\Program Files\LLVM\bin`), VS Build Tools,
  CMake, Ninja. Decomp PAL build is green: **49/49 MATCH**
  (`build_levels.py --version pal -P 8 --bin build/bin-win --rounds 5`).
- Generator script `C:\Users\irish\Desktop\strata-ai\gen_rac4_pal.py` authors the
  module from rac4-ntsc + the PAL analysis:
  - `config/pal_port_functions.tsv` — 1,205 US→PAL function remaps converted from
    `config/pal_map.tsv` (main-program places only; 960 rows are level/frontbin).
  - `config/pal_port_data_symbols.txt` — 118 moved main data symbols (splat form),
    from `config/pal/data_symbols.tsv`.
  - `hostgen.json` — id rac4-pal, serial SCES_532.85, **gp 0x002259FF** (from
    `baserom/pal/main.elf` `.reginfo`; NTSC is 0x0022597F), entry `func_001574E8`
    (same address in PAL), frame_rate 50, sources `["src"]`, skip 9,425 US-only
    files, keep 3,475.
  - host/ (dma/entry/heap/movie/pad/sound/trig/wad `.c`), `libraries.tsv`,
    `profile.cpp`, icons, README copied from rac4-ntsc.
- Build mechanics learned (`port/cmake/Games.cmake`, `tools/hostgen/program.py`):
  - Every hostgen.json table path (catalogues/symbols/sources/includes) resolves
    **relative to the decompilation source** given by `--source` — that's why the
    generated tables live in the decomp's `config/` (same convention as rac4-ntsc's
    `config/functions.tsv`). `libraries` and the module's `tables/*` glob are the
    exceptions (module dir).
  - Addresses: explicit table entries win; otherwise hostgen derives from names
    (`D_2F32B8`→0x2F32B8; `00497CB0.c`→func at 0x497CB0). Same-address functions
    need no entry — which is why the entry point needs no catalogue row.
  - `--disc` must be a plain 2048-byte ISO 9660 image (`tools/openrac_common/iso9660.py`);
    **CHD is rejected** ("not a PS2 disc image"). Use
    `C:\Users\irish\OneDrive\Desktop\file-transfers-lan\Ratchet - Gladiator (Europe Australia) (EnFrDeEsIt).bin`
    (cue says MODE1/2048; PVD verified at sector 16). `_dump.bin` (2448-byte frames)
    also won't work; the CHD works only for runtime disc loading, not hostgen.

**Build status:** ~2,500/4,801 infrastructure targets compile clean; hostgen runs
and reads the disc. Current blocker:

```
ValueError: assembly signature for func_0044A410: expected an assembly-only function
```

The inherited `asm.signatures` rows (func_0044A410 / func_0044A5C8 / func_0044A7D0)
are US addresses; in PAL those functions have C or moved. **Next step:** drop those
signature rows (or repoint at PAL addresses), then re-check `host_functions` and
`returns_64` lists the same way, and rebuild.

**Known coverage gaps (expected; upstream rac4-ntsc is menu-stage only):**

- PAL main-program catalogue = 3,538 functions (`config/pal/functions.tsv`; 12,964
  total including levels).
- ~95 root/boundary functions have no C and no PAL mapping (func_00157C58,
  func_00437EB0, func_0046xxxx/func_0050xxxx series) — retail-translated from the
  disc; retail names them by PAL address, so C code referencing US names may need
  alias/remap handling when the build gets that far.
- 9,388 src files skipped as US-only (in neither the converted catalogue nor the
  PAL catalogue).

**Build command** (from the OpenRAC root):

```powershell
$env:OPENRAC_CLANG="C:\Program Files\LLVM\bin\clang.exe"
python tools/build_port.py rac4-pal `
  --source C:\Users\irish\OneDrive\Desktop\ratchet-deadlock-port `
  --disc "C:\Users\irish\OneDrive\Desktop\file-transfers-lan\Ratchet - Gladiator (Europe Australia) (EnFrDeEsIt).bin"
```

Logs: `C:\Users\irish\Desktop\strata-ai\rac4pal-build.log`, `...build2.log`,
`...build3.log` (one per attempt: catalogue-path fix, CHD→bin fix).

**Reminder:** `config/pal_port_functions.tsv` and `config/pal_port_data_symbols.txt`
are untracked generated build inputs in this repo's working tree — never commit them
(game data / build-output rule).

### 10. BUILD SUCCEEDED (2026-12-10)

`openrac-rac4-pal.exe` (31.9 MB, SDL3 static) built clean — 3,611/3,611 targets, exit 0,
warnings only. Log: `rac4pal-build6.log`. Three fixes got it there, after the catalogue
and CHD fixes of attempts 1–3:

1. **Dropped NTSC `asm.signatures`** from the generated `hostgen.json` (generator edit).
   The three glyph-builder signatures (`func_0044A410/0044A5C8/0044A7D0`) are US-disc
   translation hints; in PAL those names have no placement (absent from `pal_map.tsv` and
   the PAL catalogue), and `asmc.py` hard-errors when a signature symbol resolves to a
   host function or is missing. `asm.signatures` removed wholesale; `asm.gp`/`asm.retail`
   kept.
2. **Removed `"."` from `includes`** (now `["include", "src"]`). The hostgen input digest
   walks every include root; `"."` made it walk the decomp's `build/` tree, racing clang
   temp files (`FileNotFoundError` on `build\tmp\cc*.i`). No root-level headers exist, so
   `"."` was redundant.
3. **Expanded the elided typedef declarations in `include/ui_object.h`** to full
   prototypes (14 lines: 7 `UiObjectFlagCallback`, 7 `UiObjectIntegerCallback`).
   `UiObjectFlagCallback func_00508C90;` is valid C (elided declarator), but clang reports
   the *written* type — the bare typedef name — so hostgen's `lower.py:744` parsed it as
   `Base(name='UiObjectFlagCallback')` and hard-stopped. Full prototypes are
   semantics-identical (all 14 `.c` definitions verified to match `s32(void*,u32,u32)` /
   `s32(void*,s32,s32)`), so decomp codegen is unaffected. The typedefs themselves stay.
   `net_session.h` / `deferred_callback_queue.h` use *pointer* typedefs — no issue there.

**Runtime setup (in progress):** the port wants `--data <project-root>` (it appends
`iso_data/rac4` itself) containing `SCES_532.85` **and `sectors.tsv`**. The disc's ISO
fileset is only 38 files (~15 MB); the ~4.3 GB of game data lives in raw sector space, so
the full setup is `python tools/extractor.py <image>.iso --game rac4 --extract --proj-path
<root>` (the C++ `openrac-extractor.exe` writes a different, insufficient layout). The
extractor requires a `.iso` suffix — `SCES_532.85.iso` is a hard link to the Gladiator
`.bin`. The disc validates against `games/rac4/game.json` (boot SHA-1
`2ca8d367…`, contents `998d38c1…`): it is the exact recorded SCES_532.85 build.

Next: run `openrac-rac4-pal.exe --data <rac4pal-data> --skip-movies --stop-on-missing`
once `sectors.tsv` + lumps are written; expect the menu stage (upstream NTSC never reaches
gameplay).

### 11. Runtime functions progress (2026-12-11)

**Boot state:** the port boots headless into the menu/data stage. Run logs:
`C:\Users\irish\Desktop\strata-ai\rac4pal-data\verify2_err.txt` (09:22), `verify3_err.txt`
(post address-fix), and `verify6_err.txt` (75-second run after the 0x163xxx series fix;
CPU-active ~74 s, 148 MB, no stall). The WAD pipeline is verified working:
`[debug] Deadlocked WAD at 01e1d800: 509392 -> 960272 bytes`.

**Functions fixed:**

- `func_004E8378` — VIF0 DMA hang (early boot stall). Fixed earlier.
- `func_0046A500` — WAD decompressor hang. Host-routed fix:
  `port/game/rac4-pal/host/wad.c` (`func_0046A500` → `openrac_wad_routine(..., "Deadlocked")`)
  plus a `libraries.tsv` row (`rac4WadDecompress2`, host, `int (int, int)`). Verified by the
  09:22 run above. Debug knobs: `OPENRAC_TRACE_WAD=1`, `OPENRAC_STUCK=<seconds>[:<frames>]`.
- `func_00460138` / `func_00460158` — US/PAL address mismatch: bound at name-derived US
  addresses while the PAL game calls `0x00460978`/`0x00460998`. Root cause: hostgen's
  `code_places()` (`port/tools/hostgen/program.py`) prefers the address in the function name;
  catalogue rows (`config/pal_port_functions.tsv:413-414`) land in `program.symbols` and are
  ignored whenever the name states an address — hostgen's "Places with no function" report
  cannot see this (it checks `places` only). Fixed with two rows appended to
  `config/pal_port_executable_functions.tsv`, the designated mechanism whose header states
  exactly this ("The catalogue alone cannot do this… this table's `executable_entry_at` wins");
  its other 97 rows already worked (`func_00460020`→`0x00460860` etc.). Verified: the rebuild
  binds both at the PAL addresses (`functions.c:2685-2686`) and the 75-second run
  (`verify3_err.txt`) logs zero hits for either address.
- `func_00163980` — the `0x00163a28` coverage gap (open issue 1 below). `src/core/00163980.c`
  un-skipped in `port/game/rac4-pal/hostgen.json` and bound at its PAL place with an
  `executable_functions` row `func_00163980  0x00163A28`. Verified: `functions.c` binds it at
  `0x00163A28` with a thunk, and the 75-second run logs zero hits for `0x00163a28`.
- **0x163xxx boot series rebind (2026-12-11).** The same name-stated-US-address trap that hit
  `func_00460138/158` also affects the whole `0x1630A0…0x163AD8` boot family: every included
  member was bound at its US name address while the PAL game calls the PAL place. After fixing
  `func_00163980` the run advanced and fired the next member (`0x00163a98` = `func_001639F0`),
  so the whole included series was rebound in one pass via `config/pal_port_executable_functions.tsv`
  rows (PAL places from `config/pal/map.tsv`, all 100.00): `func_001630A0→0x001630A8`,
  `func_00163218→0x00163220`, `func_001634A8→0x00163550`, `func_00163808→0x001638B0`,
  `func_00163958→0x00163A00`, `func_00163960→0x00163A08`, `func_001639F0→0x00163A98`,
  `func_00163AD8→0x00163B80`. Verified: all bound at PAL addresses; zero series errors.
- **Three more series un-skips (2026-12-11).** The now-advancing code called two more skipped
  series members (`func_00163928`, `func_00163840` warned "no C … does nothing"); `func_00163840`
  also calls `func_001634F0`. All three are 100.00-matched with clean dependencies (data
  `D_21D940`/`D_0021DF40/48/50/58` are name-derived and not on the moved list; callees
  `func_00126E20`/`func_00157F98` already included), so they were un-skipped and bound at their
  PAL places: `func_001634F0→0x00163598`, `func_00163840→0x001638E8`, `func_00163928→0x001639D0`.
  Verified: all three bound at PAL addresses; their warnings gone.

**Open function issues, in order:**

1. ~~`0x00163a28` — coverage gap.~~ **RESOLVED 2026-12-11** — `func_00163980` un-skipped and
   bound at `0x00163A28`; the whole 0x163xxx series rebound (see "Functions fixed" above).
   `verify6_err.txt` logs zero series errors.

2. **`0x00460560` — unmapped (still open).** In no catalogue, not in `pal/map.tsv`, not in
   `nonmatching/`. Classification so far: it lies *inside* an unmatched 1224-byte function placed
   at PAL `0x00460230` (`config/pal/inventory.tsv` ~line 2720, main program) — no function
   *starts* at `0x460560`. So this is not a binding gap; the containing function needs decomp
   matching (and possibly a split) before `0x00460560` can resolve. Fired once per run
   (`verify6_err.txt`). **This is matching work** — needs a `tools/claims.py` reservation +
   GitHub issue #112 coordination per AGENTS.md, and edits under the decomp `src/` (outside this
   session's no-src-edit constraint).

3. **No-C functions reached at boot (still open)** — each warns "has no C in the port yet; it
   does nothing": `func_00454140` (known, `config/pal/functions.tsv:2396`, 14 level placements),
   `func_0048F960`, `func_004E0638`. These have no matched C anywhere (unlike the 0x163xxx series,
   which was matched-but-skipped), so covering them is new matching work — same claims/coordination
   requirement as item 2.

4. **`func_00000000` NULL-call warning (new artifact, 2026-12-11).** After enabling the real
   `func_001634F0` state machine, one run logs `func_00000000 has no C … does nothing`: the
   state machine calls a handler through `D_0021DF40/48/50/58` (or the `D_21D940[3]` callback)
   that is NULL at that point. The runtime catches it (no crash; boot unaffected). Likely a data
   -initialisation difference (the handler tables are not populated before this runs in the port),
   not a matching error. Watch for state-machine desync in gameplay; if seen, the fix is data init,
   not these functions. Reverting the `func_001634F0` un-skip would silence it but leave the state
   machine a no-op.

Cross-release references checked: all 14 OpenRAC ports are already local under `port/game/`
(rac1…rac4, ntsc/pal variants); nothing to download — other games do not share these addresses,
and this game's remap data is already in the decomp catalogues.

**Next:** item 1 (0x163xxx series) is done and verified. Items 2–3 (`0x00460560` containment +
the three no-C boot functions) are decomp matching work requiring `tools/claims.py` reservations
and issue #112 coordination, plus edits under the decomp `src/` — flag to the user before starting.
Also keep an eye on the `func_00000000` NULL-call artifact (item 4).

## 12. Decomp matching / launch-pipeline track (2026-12-12)

Separate from the GUI and the native-port tracks above: the **decomp itself** (this repo's
`src/`) sits at **12,114 / 18,401 functions (65.8%), 32.67% of code** (PAL), and cross-port
matching is **exhausted** — no further function is landable from the rac2/rac3 donors. Producing
a *launchable rebuilt binary* from the decomp is its **open question #1** (full image → link at
retail addresses → WAD pack + loader → disc); the state, the three honest paths and the
proof-of-concept steps are recorded in **`rac4_launch_plan.md`** (repo root), paused for later.
The verified DNAS cipher tools (`include/dnas.h`, `tools/dnas.py`) are committed there; the 6
DNAS-protected level functions are **not** cross-port landable (their donor C is not byte-exact —
see `build/crossport/stuck_functions.md`, local-only).
