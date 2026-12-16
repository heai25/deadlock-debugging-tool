# Rac4 Workbench â€” handoff plan

**For:** the next AI working on this. **Project:** `Rac4 Workbench`, a desktop GUI
front end for the Ratchet: Deadlocked decompilation (`OpenRAC/rac4-decomp`).
**Style reference:** the Kirikae Debugger (`C:\Users\irish\Desktop\strata-ai\kirikae-debugger`).

This document records where the work stands and what is left, so a fresh session
can pick it up without re-deriving anything.

---

## 1. What this tool is

One desktop window (Rust + `eframe`/`egui` 0.31) that drives the repo's own
matching tooling â€” `tools/wave.py`, `tools/try_func.py`, `tools/claims.py`,
`tools/progress.py`, `tools/levels.py`, `tools/match_map.py`,
`tools/auto_structs.py`, `tools/nonmatching.py` â€” plus setup/build commands.

Hard rules it respects (from the repo's `AGENTS.md` / `docs/agents/worker.md`):

- It **never edits the repo's scripts** and **never commits** anything.
- Candidate C files are written **only** to `build/try/<func>/`.
- Matching work follows: one open match PR per contributor, â‰¥10 functions per
  commit, generated files only in the last commit, no game data / disassembly /
  proprietary toolchain committed.
- Plain C only in candidates: no register pins, no inline asm (except the
  `include/vu0.h` helpers), no barriers, no `volatile`, no `#define` aliases,
  no hardcoded addresses. Names by address only. Budget enforced by `BUDGET`.

## 2. Where the code lives

- **App:** `C:\Users\irish\Desktop\strata-ai\rac4-workbench\`
  - `Cargo.toml` â€” deps: `eframe = "0.31"`, `rfd = "0.15"`, `serde`, `serde_json`.
    Release profile: `opt-level=3`, `lto="thin"`, `strip=true`.
  - `src/main.rs` â€” the `App`, all 8 tabs, the job-runner wiring, helpers.
  - `src/settings.rs` â€” persisted settings (`%APPDATA%\rac4-workbench\settings.json`).
  - `src/jobs.rs` â€” process launch, colour-coded log buffer, kill/running checks.
  - `src/repo.rs` â€” parses the repo catalogues, match map, claims, waves, try
    folders, level table, and `progress/report.json`; full SHA-1 (no deps).
  - `src/audit.rs` â€” portability scan, patch dry-run, extract audit.
  - `src/toolkit.rs` â€” the tools-switches table: each rac4 tool with its enable
    switch and flag/option switches (only rac4 tools; no Kirikae debug tooling).
    The side panel reads it and persists flips in `Settings.tool_sw`.
  - `Launch Rac4 Workbench.cmd`, `install.ps1`, `README.md`.
- **Target repo:** `C:\Users\irish\OneDrive\Desktop\ratchet-deadlock-port`
  (this is the `rac4-decomp` checkout; not a git repo in this snapshot).

## 3. Current state â€” DONE

- All five source modules compile; `cargo build --release` is clean (warnings only).
- `target\release\rac4-workbench.exe` builds (~6.2 MB) and **launches** â€” smoke
  test confirmed the window opens with title "Rac4 Workbench" and stays running;
  the Ghidra tab was verified to render.
- Tabs implemented: **Setup & build, Progress, Functions, Levels, Try, Waves,
  Claims, Checks, Ghidra, Console.**
- **Levels tab** (level mapping): lists all 47 Ratchet: Deadlocked levels with
  per-level ELF path, directory, size, function count and matched-vs-open
  stats (from `config/overlay_functions.tsv` + the dumped level ELFs), plus a
  rescan button and a total line. Verified rendering via launch screenshot:
  "47 levels Â· functions 52831 matched / 290099 total (237268 open)", rows
  L14 campaign/14_ghost_station â€¦ multiplayer/46_temple_of_dark.
- **Levels drill-down**: each level row has a `list` button that shows every
  function discovered for it (paged, filterable) from `Settings.sweep_dir`
  (default `C:\Users\irish\rac4_iso\func_inventory`). Primary source:
  `inventory_<ver>_levels.tsv`, written by `C:\Users\irish\rac4_iso\level_inventory.py`,
  which drives the repo's own proven discovery rules (`tools/inventory.py`
  Section/entries) over every level ELF â€” PAL: 14 distinct programs, 346,099
  rows over the 47 levels, ~99.4% of each `.text` covered (L01: 8,232 funcs).
  Verified for all 47: no coverage gaps; the residual ~0.55% of `.text` is
  zero/fill padding (L01's 17,244 gap bytes contain 0 code words). The Levels
  tab header also shows the discovered total (`lv_disc`). The level table's
  per-level funcs/open now use the full inventory as denominator (matched =
  inventory functions that already have a `.c` in `src/overlays`), so the tab
  carries the entire level, not just the US-list subset. `matched` comes from
  the repo's match map (`config/<ver>/map.tsv`, status `match`, places
  `level_NN:.text:addr:size`) â€” the authoritative "C builds to this disc"
  signal (PAL: 6,529 of 346,099 matched; L00 41.7% thanks to shared funcs).
  An earlier stem-address intersection gave a bogus 128 because the C names
  are US addresses while the inventory is PAL.
  Fallback: the Ghidra clean sweep `functions_<nn>_<name>.clean.tsv` from
  `clean_sweep.py` (drops bss-junk and >64KB runaway bodies; `sweep_report.tsv`
  has per-level coverage). Note: the repo's `config/overlay_functions.tsv` is
  **US**-based (docs/build/levels.md), which is why ~410 addresses per level
  are absent from the PAL ELFs â€” a version difference, not a discovery miss.
- Side panel (Kirikae-style, design only â€” **no Kirikae debug tooling**):
  - **Game** â€” folder picker that scans for the Deadlocked binaries
    (`SCUS_974.65.elf/.iso`, PAL `SCES_532.85.*`, any built `.elf`) with a
    dropdown + Browse; the pick is persisted (`game_dir` / `game_selected`).
  - **Tools** â€” a switch per rac4 tool (try_func, wave, progress, build, levels,
    claims, match_map, auto_structs): enable/disable toggle, flag/option switches
    (`--diff`, `--no-budget`, `--arm`, `--queue`, `--main`, `--near`, count,
    budget, JOBS), a â–¶ run button that uses the current flags, a filter box,
    "All off", and an "N tool(s) on" count. Flips persist in `tool_sw`.
  - **Repository / Now** â€” repo/python/bash paths, owner, version, JOBS, budget,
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
    Python 3.9â€“3.13 + `pyghidra` + `JPype1`; the repo `venv` (3.12) now has them
    (installed offline from Ghidra's bundled `pypkg/dist` wheels). Address size
    uses `hi.getOffset() - lo.getOffset() + 1` (GenericAddress has no
    `distanceTo`). Verified: `main.elf` â†’ **6,678 functions**.
- **Disc â†’ ELF workflow (done for PAL):** the user's dump was
  `Ratchet - Gladiator (Europe Australia).chd` (PAL, `SCES_532.85`). `chdman
  extracthd` (MAME 0.289, installed via winget to `C:\Users\irish\mame`) gives a
  **2448-byte-frame** raw image; `levels.py` wants **2048** (`SECTOR=0x800`).
  ISO9660 sector N sits at frame N offset 0 (PVD frame 16, terminator 17, root
  dir LBA 261 with `SYSTEM.CNF`/`SCES_532.85`/`IOPRP30`), so a strided copy
  (first 2048 of each 2448 frame â†’ `C:\Users\irish\rac4_iso\SCES_532.85.iso2048`)
  fixes it; then `levels.py --version pal dump --iso <that>` wrote
  `baserom\pal\{SCES_532.85, main.elf, frontbin.elf}` + 47 level ELFs.
- Launcher, `install.ps1` (Desktop + Start Menu shortcuts), and README written.

## 4. Remaining work â€” TODO

1. **End-to-end smoke test against the real repo.** The app was only verified to
   launch, not to actually run a repo command. Verify at least:
   - Functions tab populates from `config/functions.tsv` + `overlay_functions.tsv`.
   - Progress tab reads `progress/report.json` (currently 23.36% code / 57.34%
     functions; see Â§6).
   - Try tab runs `tools/try_func.py` and shows the verdict from `runs.log`.
   - Console shows colour-coded output and the exit line.
2. **Prerequisites â€” DONE except the disc.** As of 2026-12-09 the environment is
   set up (internet was down earlier, now back):
   - **Python 3.12.10** installed per-user at
     `C:\Users\irish\AppData\Local\Programs\Python\Python312\python.exe` (a 3.12.8
     also pre-exists under the `pythoncore-3.12-64` layout; `py -3.12` picks that one).
   - **`venv\`** built on 3.12.10 with all pinned packages installed and importing
     (`splat`â†splat64, spimdisasm, rabbitizer, n64img, pygfxd, crunch64, pyelftools,
     pyyaml, tqdm). `pygfxd` has a **cp312-only** wheel â€” 3.15 would NOT work.
   - **`toolchain\sn-prodg-3.01`** (SN GCC 2.95.3 `ee-gcc2953.exe`) and
     **`toolchain\sn-prodg-24`** cloned.
   - **`tools\ext\m2c`** and **`tools\ext\asm-differ`** cloned (asm-differ entry is
     `diff.py`).
   - **`private\newlib`** + **`private\include\stddef.h`** via `tools\get_newlib.sh`
     (the partial-clone checkout needed one retry to fetch blobs from sourceware).
    - **Disc resolved 2026-12-15/16:** the US disc was already on the machine at
      `R:\ps2 roms\Ratchet - Deadlocked (USA) (En,Fr,Es).iso` (4,356,898,816 B); its
      `SCUS_974.65` loader SHA-1 matched `aa91b1c3b9b1a244320c47580b77342ef9856e95`.
      `baserom\SCUS_974.65` copied; `baserom\SCUS_974.65.iso` is a symlink to the R:
      image (elevated `mklink`, 2026-12-16). `levels.py dump --iso` wrote
      `baserom\us\` (main.elf, frontbin.elf, 47 level ELFs); `levels.py check` 49/0.
      `unpack_wad.py` + `split_image.py --manifest` produced
      `baserom\SCUS_974.65.elf` (17 sections, entry 0x1574e8) + `config\sections.txt`.
      Overlays: wrench v0.6 prebuilt Windows binaries at `tools\ext\wrench\dist\`
      (no C++ compiler here); `wrenchbuild unpack -g dl -r us` wrote
      `R:\ratchet-overlays\us` (5.96 GB, 47 overlay.elf); `private\overlays` is a
      directory junction to it. Dumps also staged into
      `strata-ai\recompilers\rac4-rec-data\{us,pal}` for the recomp tools.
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
- `tools/wave.py claim WAVE ID --count N` Â· `status NAME` Â· `land NAME [--reject ...] [--dry-run]` Â· `stage [funcs...] [--max F]`
- `venv/bin/python tools/try_func.py FUNC pN.c [--diff] [--no-budget] [--arm=NAME]` (work dir `build/try/<func>/`, arms in `build/try/<func>/NAME/`)
- `tools/claims.py claim|release|who OWNER [funcs]` Â· `list` Â· `lock OWNER` / `unlock OWNER`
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
  github.com return HTTP 200). Everything fetchable has been fetched (see Â§4 item 2).
- Windows; shell is PowerShell. Rust 1.100.1, cargo at `C:\Users\irish\.cargo\bin\cargo.exe`.
- **Python 3.12.10 installed** per-user at
  `C:\Users\irish\AppData\Local\Programs\Python\Python312\python.exe` (this is what
  `venv\` is built on). A **3.12.8** also pre-exists under the newer `pythoncore-3.12-64`
  layout (`C:\Users\irish\AppData\Local\Python\pythoncore-3.12-64\python.exe`); the
  `py -3.12` launcher resolves to that one. Both are 3.12 and work. The old default
  **3.15.2** (`Programs\Python\Python315`) is **too new** for the pinned packages â€”
  `pygfxd` ships a cp312-only wheel, and splat64/spimdisasm/rabbitizer predate 3.13+.
  Use `venv\Scripts\python.exe` (or `py -3.12`), never bare `python` for repo work.
- Git Bash: `C:\Program Files\Git\bin\bash.exe` (GNU bash 5.3.15). `bash` on PATH is the WSL stub â€” use the Git Bash path.
- Docker CLI 29.9.3 present, daemon unreachable.
- Disc SHA-1 expected: `aa91b1c3b9b1a244320c47580b77342ef9856e95` (`baserom/SCUS_974.65.iso`);
  verified 2026-12-15 against `R:\ps2 roms\Ratchet - Deadlocked (USA) (En,Fr,Es).iso`.
- Progress snapshot (regenerated 2026-12-16): US — 11,043 / 18,375 functions (60.10%),
  1,471,928 / 5,773,240 bytes (25.50%); PAL — 12,888 / 18,679 (69.00%),
  2,128,504 / 5,805,844 bytes (36.66%). `progress.py --check` still reports 350
  coverage problems (needs rebuild + `match_map.py --write`).
- Game-data folders excluded from Defender real-time scans 2026-12-16 (sample-review
  popups): `R:\ps2 roms`, `R:\ratchet-overlays`, the decomp repo, `rac4_iso`,
  `rac4-workbench`, `rac4pal-data`.
- Row counts: `config/functions.tsv` 8021 data rows; `config/overlay_functions.tsv`
  10851; `config/us/map.tsv` 13608.
- Correct clone URLs (from the repo's own `docs/build/toolchain.md` and `README.md`;
  the workbench's Setup buttons now use these):
  - `toolchain/sn-prodg-3.01` â† `https://github.com/AngheloAlf/SN-Systems-ProDG_for_PS2_3.01`
  - `toolchain/sn-prodg-24` â† `https://github.com/AngheloAlf/sce_ps2_sdk_24`
  - `tools/ext/m2c` â† `https://github.com/matt-kempster/m2c`
  - `tools/ext/asm-differ` â† `https://github.com/simonlindholm/asm-differ`

## 7. Do NOT

- Do not implement the OpenRAC-side items from `openrac_rac4_debug_build_plan.md`
  (`games/rac4/host/tools.c`, overlay tabs, extractor validator, SDK plugins,
  `tools/sync_rac4_decomp.py`) â€” those paths do not exist in this checkout.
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

## 9. OpenRAC native port â€” `rac4-pal` module (in progress, updated 2026-12-10)

Separate track from the GUI above: building **Ratchet: Deadlocked PAL (SCES_532.85)
as a native PC port** with OpenRAC (`C:\Users\irish\Desktop\strata-ai\OpenRAC`),
module at `OpenRAC\port\game\rac4-pal`. Not the decomp+PCSX2 route.

**Done:**

- Toolchain verified: Clang 22.1.8 (`C:\Program Files\LLVM\bin`), VS Build Tools,
  CMake, Ninja. Decomp PAL build is green: **49/49 MATCH**
  (`build_levels.py --version pal -P 8 --bin build/bin-win --rounds 5`).
- Generator script `C:\Users\irish\Desktop\strata-ai\gen_rac4_pal.py` authors the
  module from rac4-ntsc + the PAL analysis:
  - `config/pal_port_functions.tsv` â€” 1,205 USâ†’PAL function remaps converted from
    `config/pal_map.tsv` (main-program places only; 960 rows are level/frontbin).
  - `config/pal_port_data_symbols.txt` â€” 118 moved main data symbols (splat form),
    from `config/pal/data_symbols.tsv`.
  - `hostgen.json` â€” id rac4-pal, serial SCES_532.85, **gp 0x002259FF** (from
    `baserom/pal/main.elf` `.reginfo`; NTSC is 0x0022597F), entry `func_001574E8`
    (same address in PAL), frame_rate 50, sources `["src"]`, skip 9,425 US-only
    files, keep 3,475.
  - host/ (dma/entry/heap/movie/pad/sound/trig/wad `.c`), `libraries.tsv`,
    `profile.cpp`, icons, README copied from rac4-ntsc.
- Build mechanics learned (`port/cmake/Games.cmake`, `tools/hostgen/program.py`):
  - Every hostgen.json table path (catalogues/symbols/sources/includes) resolves
    **relative to the decompilation source** given by `--source` â€” that's why the
    generated tables live in the decomp's `config/` (same convention as rac4-ntsc's
    `config/functions.tsv`). `libraries` and the module's `tables/*` glob are the
    exceptions (module dir).
  - Addresses: explicit table entries win; otherwise hostgen derives from names
    (`D_2F32B8`â†’0x2F32B8; `00497CB0.c`â†’func at 0x497CB0). Same-address functions
    need no entry â€” which is why the entry point needs no catalogue row.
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
  func_00437EB0, func_0046xxxx/func_0050xxxx series) â€” retail-translated from the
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
`...build3.log` (one per attempt: catalogue-path fix, CHDâ†’bin fix).

**Reminder:** `config/pal_port_functions.tsv` and `config/pal_port_data_symbols.txt`
are untracked generated build inputs in this repo's working tree â€” never commit them
(game data / build-output rule).

### 10. BUILD SUCCEEDED (2026-12-10)

`openrac-rac4-pal.exe` (31.9 MB, SDL3 static) built clean â€” 3,611/3,611 targets, exit 0,
warnings only. Log: `rac4pal-build6.log`. Three fixes got it there, after the catalogue
and CHD fixes of attempts 1â€“3:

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
   the *written* type â€” the bare typedef name â€” so hostgen's `lower.py:744` parsed it as
   `Base(name='UiObjectFlagCallback')` and hard-stopped. Full prototypes are
   semantics-identical (all 14 `.c` definitions verified to match `s32(void*,u32,u32)` /
   `s32(void*,s32,s32)`), so decomp codegen is unaffected. The typedefs themselves stay.
   `net_session.h` / `deferred_callback_queue.h` use *pointer* typedefs â€” no issue there.

**Runtime setup (in progress):** the port wants `--data <project-root>` (it appends
`iso_data/rac4` itself) containing `SCES_532.85` **and `sectors.tsv`**. The disc's ISO
fileset is only 38 files (~15 MB); the ~4.3 GB of game data lives in raw sector space, so
the full setup is `python tools/extractor.py <image>.iso --game rac4 --extract --proj-path
<root>` (the C++ `openrac-extractor.exe` writes a different, insufficient layout). The
extractor requires a `.iso` suffix â€” `SCES_532.85.iso` is a hard link to the Gladiator
`.bin`. The disc validates against `games/rac4/game.json` (boot SHA-1
`2ca8d367â€¦`, contents `998d38c1â€¦`): it is the exact recorded SCES_532.85 build.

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

- `func_004E8378` â€” VIF0 DMA hang (early boot stall). Fixed earlier.
- `func_0046A500` â€” WAD decompressor hang. Host-routed fix:
  `port/game/rac4-pal/host/wad.c` (`func_0046A500` â†’ `openrac_wad_routine(..., "Deadlocked")`)
  plus a `libraries.tsv` row (`rac4WadDecompress2`, host, `int (int, int)`). Verified by the
  09:22 run above. Debug knobs: `OPENRAC_TRACE_WAD=1`, `OPENRAC_STUCK=<seconds>[:<frames>]`.
- `func_00460138` / `func_00460158` â€” US/PAL address mismatch: bound at name-derived US
  addresses while the PAL game calls `0x00460978`/`0x00460998`. Root cause: hostgen's
  `code_places()` (`port/tools/hostgen/program.py`) prefers the address in the function name;
  catalogue rows (`config/pal_port_functions.tsv:413-414`) land in `program.symbols` and are
  ignored whenever the name states an address â€” hostgen's "Places with no function" report
  cannot see this (it checks `places` only). Fixed with two rows appended to
  `config/pal_port_executable_functions.tsv`, the designated mechanism whose header states
  exactly this ("The catalogue alone cannot do thisâ€¦ this table's `executable_entry_at` wins");
  its other 97 rows already worked (`func_00460020`â†’`0x00460860` etc.). Verified: the rebuild
  binds both at the PAL addresses (`functions.c:2685-2686`) and the 75-second run
  (`verify3_err.txt`) logs zero hits for either address.
- `func_00163980` â€” the `0x00163a28` coverage gap (open issue 1 below). `src/core/00163980.c`
  un-skipped in `port/game/rac4-pal/hostgen.json` and bound at its PAL place with an
  `executable_functions` row `func_00163980  0x00163A28`. Verified: `functions.c` binds it at
  `0x00163A28` with a thunk, and the 75-second run logs zero hits for `0x00163a28`.
- **0x163xxx boot series rebind (2026-12-11).** The same name-stated-US-address trap that hit
  `func_00460138/158` also affects the whole `0x1630A0â€¦0x163AD8` boot family: every included
  member was bound at its US name address while the PAL game calls the PAL place. After fixing
  `func_00163980` the run advanced and fired the next member (`0x00163a98` = `func_001639F0`),
  so the whole included series was rebound in one pass via `config/pal_port_executable_functions.tsv`
  rows (PAL places from `config/pal/map.tsv`, all 100.00): `func_001630A0â†’0x001630A8`,
  `func_00163218â†’0x00163220`, `func_001634A8â†’0x00163550`, `func_00163808â†’0x001638B0`,
  `func_00163958â†’0x00163A00`, `func_00163960â†’0x00163A08`, `func_001639F0â†’0x00163A98`,
  `func_00163AD8â†’0x00163B80`. Verified: all bound at PAL addresses; zero series errors.
- **Three more series un-skips (2026-12-11).** The now-advancing code called two more skipped
  series members (`func_00163928`, `func_00163840` warned "no C â€¦ does nothing"); `func_00163840`
  also calls `func_001634F0`. All three are 100.00-matched with clean dependencies (data
  `D_21D940`/`D_0021DF40/48/50/58` are name-derived and not on the moved list; callees
  `func_00126E20`/`func_00157F98` already included), so they were un-skipped and bound at their
  PAL places: `func_001634F0â†’0x00163598`, `func_00163840â†’0x001638E8`, `func_00163928â†’0x001639D0`.
  Verified: all three bound at PAL addresses; their warnings gone.

**Open function issues, in order:**

1. ~~`0x00163a28` â€” coverage gap.~~ **RESOLVED 2026-12-11** â€” `func_00163980` un-skipped and
   bound at `0x00163A28`; the whole 0x163xxx series rebound (see "Functions fixed" above).
   `verify6_err.txt` logs zero series errors.

2. **`0x00460560` â€” unmapped (still open).** In no catalogue, not in `pal/map.tsv`, not in
   `nonmatching/`. Classification so far: it lies *inside* an unmatched 1224-byte function placed
   at PAL `0x00460230` (`config/pal/inventory.tsv` ~line 2720, main program) â€” no function
   *starts* at `0x460560`. So this is not a binding gap; the containing function needs decomp
   matching (and possibly a split) before `0x00460560` can resolve. Fired once per run
   (`verify6_err.txt`). **This is matching work** â€” needs a `tools/claims.py` reservation +
   GitHub issue #112 coordination per AGENTS.md, and edits under the decomp `src/` (outside this
   session's no-src-edit constraint).

3. **No-C functions reached at boot (still open)** â€” each warns "has no C in the port yet; it
   does nothing": `func_00454140` (known, `config/pal/functions.tsv:2396`, 14 level placements),
   `func_0048F960`, `func_004E0638`. These have no matched C anywhere (unlike the 0x163xxx series,
   which was matched-but-skipped), so covering them is new matching work â€” same claims/coordination
   requirement as item 2.

4. **`func_00000000` NULL-call warning (new artifact, 2026-12-11).** After enabling the real
   `func_001634F0` state machine, one run logs `func_00000000 has no C â€¦ does nothing`: the
   state machine calls a handler through `D_0021DF40/48/50/58` (or the `D_21D940[3]` callback)
   that is NULL at that point. The runtime catches it (no crash; boot unaffected). Likely a data
   -initialisation difference (the handler tables are not populated before this runs in the port),
   not a matching error. Watch for state-machine desync in gameplay; if seen, the fix is data init,
   not these functions. Reverting the `func_001634F0` un-skip would silence it but leave the state
   machine a no-op. **Root-caused 2026-12-14 â€” see section 13**: the handler tables are
   statically-initialized retail image data (`0x21DFC8â€“0x21DFE7`, 8 handler pointers) that no code
   ever writes; the port's guest image lacks them. Seed values, binding rows and the
   registrar-collision warning are in section 13.

Cross-release references checked: all 14 OpenRAC ports are already local under `port/game/`
(rac1â€¦rac4, ntsc/pal variants); nothing to download â€” other games do not share these addresses,
and this game's remap data is already in the decomp catalogues.

**Next:** item 1 (0x163xxx series) is done and verified. Items 2â€“3 (`0x00460560` containment +
the three no-C boot functions) are decomp matching work requiring `tools/claims.py` reservations
and issue #112 coordination, plus edits under the decomp `src/` â€” flag to the user before starting.
Also keep an eye on the `func_00000000` NULL-call artifact (item 4).

## 12. Decomp matching / launch-pipeline track (2026-12-12)

Separate from the GUI and the native-port tracks above: the **decomp itself** (this repo's
`src/`) sits at **12,114 / 18,401 functions (65.8%), 32.67% of code** (PAL), and cross-port
matching is **exhausted** â€” no further function is landable from the rac2/rac3 donors. Producing
a *launchable rebuilt binary* from the decomp is its **open question #1** (full image â†’ link at
retail addresses â†’ WAD pack + loader â†’ disc); the state, the three honest paths and the
proof-of-concept steps are recorded in **`rac4_launch_plan.md`** (repo root), paused for later.
The verified DNAS cipher tools (`include/dnas.h`, `tools/dnas.py`) are committed there; the 6
DNAS-protected level functions are **not** cross-port landable (their donor C is not byte-exact â€”
see `build/crossport/stuck_functions.md`, local-only).

## 13. State-machine handler tables â€” hang root cause + rebuild requirements (2026-12-14)

Resolves the open item 4 (`func_00000000` NULL-call / spin) from section 11.

**Root cause.** `func_001634F0` (PAL `0x163598`) dispatches handlers through four 2-slot tables
(`D_0021DF40-48-50/58`, moved to `0x21DFC8/D0/D8/E0`). **No code in PAL main reads or writes those
tables except the state machine itself** â€” grep over all of `asm/pal/main` in both the `addiu`-computed
and offset forms finds only `func_00163598` (the two `net_text` `-0x2028`/`-0x2020` hits use a
`lui 0x1A` base â†’ `0x1ADFD8`/`0x1ADFE0`, unrelated; the two `.text` `-0x2030` hits likewise use
`lui 0x1D` â†’ `0x1CDFD0`). The retail image **statically initializes** the tables (dump of
`baserom/pal/main.elf`, PROGBITS section @ vaddr `0x21DD00` / off `0xA5300`):

```
0x21DFC8: 00163A28  00163AD0  00163A98  00163B68
0x21DFD8: 00163AA0  00163B80  00163AC8  00163B88
0x21DFE8: 0000003C  00000001   (trailing words; the machine never reads them)
```

The port's guest image had zeros there â†’ NULL handler â†’ `func_00000000 has no C` â†’ the state word
never advances â†’ `func_001634A8`'s `do { func_001634F0(0); } while (func_00163928() != 0)` pump
loop spins forever.

**Slot map (post-move names):**

| Table | PAL addr | [0] | [1] | Used by |
|---|---|---|---|---|
| `D_0021DF40` | `0x21DFC8` | `func_00163980` @ `0x163A28` | `func_00163AD0` @ `0x163AD0` | state 0 |
| `D_0021DF48` | `0x21DFD0` | `func_001639F0` @ `0x163A98` | `func_00163AC0` @ `0x163B68` | state 1 (flag-clear path), state 4 |
| `D_0021DF50` | `0x21DFD8` | `func_001639F8` @ `0x163AA0` | `func_00163AD8` @ `0x163B80` | state 1 (`& 4` path) |
| `D_0021DF58` | `0x21DFE0` | `func_00163AC8` @ `0x163AC8` | `func_00163AE0` @ `0x163B88` | state 2, state 4 |

`func_00163AC8` has no map.tsv counterpart â€” it is the `jr $ra` inside the unmapped 16-byte stub at
`0x163AC0` (`sltu $v0,$zero,$v0 / nop / jr $ra / addiu $v0,$zero,1`), an always-returns-1 thunk;
the port shim is `src/core/00163AC8.c`.

**Bindings â€” done.** All eight handlers are now in `config/pal_port_executable_functions.tsv`:
pre-existing rows `func_00163980â†’0x163A28`, `func_001639F0â†’0x163A98`, `func_00163AD8â†’0x163B80`
plus new rows `func_001639F8â†’0x163AA0`, `func_00163AC8â†’0x163AC8`, `func_00163AD0â†’0x163AD0`,
`func_00163AC0â†’0x163B68`, `func_00163AE0â†’0x163B88`. The four newly bound handlers are 100.00
matches, audited data-free or aligned (`func_001639F8.c`/`func_00163AE0.c` have no `D_` symbols;
`func_00163AC0.c` reads `D_1D229C`, now moved to `0x1D231C`; `func_00163AD0.c` uses
`D_001D2280`/`D_001C20C0`, name-derived and correct against the retail asm).

**Still required on the port side:** seed the guest image at `0x21DFC8â€“0x21DFE7` with the eight
pointers above. Nothing to seed for the state block `0x21D9C0` â€” it is .bss (zero at boot;
`func_00163840` initializes it at runtime).

**Moved data entries verified.** `config/pal_port_data_symbols.txt` lines 121â€“126
(`D_1D229Câ†’0x1D231C`, `D_21D940â†’0x21D9C0`, `D_0021DF40â†’0x21DFC8`, `DF48â†’0x21DFD0`,
`DF50â†’0x21DFD8`, `DF58â†’0x21DFE0`) match the retail image exactly; the neighbors at lines 64â€“66
(`D_0021D9B0â†’0x21DA30`, `D_0021DF08â†’0x21DF90`, `D_0021DFA4â†’0x21E02C`) corroborate the +0x80/+0x88
shift. This also closes the `0x1D229C`/`0x1D231C` split: `D_001D2280[0x27]` = `0x1D2280+0x9C` =
`0x1D231C` = moved `D_1D229C` â€” one guest word, as in retail.

**âš  Registrar collision â€” CONFIRMED in the port build; fixed 2026-12-14.** The retail image also
holds a separate R region at `0x21DF20â€“0x21DF5F` (all zeros at boot): `func_004547C0` (registrar,
`src/pal/core/004547C0.c`) writes `0x21DF20-30-40` (retail asm `addiu -0x20E0/-0x20D0/-0x20C0` off
`0x220000`), and `func_004FADB8` (`D_0021DF50 |= 1`) / `func_004F9690` (`D_0021DF50 |= 4`) write
`0x21DF50` (retail asm `addiu -0x20B0`). The port's hostgen resolves data names **globally**
(`read_symbols` over `cfg["symbols"]`), so the moved `D_0021DF40`/`D_0021DF50` (â†’ the state
machine's tables `0x21DFC8`/`0x21DFD8`) also re-pointed these three. The generated build had the
registrar storing data pointers into table A (`gen/pal/core/004547C0.c:38` â†’ `0x0021DFC8u`) and
the flag writers doing `0x0021DFD8u |= 4` / `|= 1` (`gen/pal/game/004F9690.c:37`,
`gen/pal/game/004FADB8.c:71`) â€” corrupting S the moment sound init ran. All three are **in** the
port build (`functions.c` rows 2513/5761/5778, each with a thunk), so exclusion was not an option.

**Fix applied 2026-12-14:** the registrar/flag-writer references were renamed to the R-region
variants `D_0021DF40_`/`D_0021DF50_` (trailing-underscore pattern â€” precedent `D_21D940_` in
`src/core/001638E8.c`; the decomp reloc audit's `NAME` regex accepts a trailing `_`, so
`audit_relocs.name_addr` still resolves them to `0x21DF40`/`0x21DF50` with no
`config/pal/data_symbols.tsv` entry needed) in `src/pal/core/004547C0.c`, `src/pal/game/004F9690.c`
and `src/pal/game/004FADB8.c`, and `config/pal_port_data_symbols.txt` gained
`D_0021DF40_ = 0x0021df40` / `D_0021DF50_ = 0x0021df50`. The state machine keeps
`D_0021DF40-48/50/58` (moved to the tables). **Re-run hostgen + the port build to pick this up.**
The `DF20`/`DF30` writes (read by `func_00454878`/`func_004FA8D0`/`func_004FAFE8`) were never
affected â€” those names are not on the moved list.

Guest-memory note (from the port repo, `C:\Users\irish\Desktop\strata-ai\OpenRAC`):
`Memory::create` **clears** guest RAM at boot and nothing seeds data â€” the tables therefore start
zero (the `func_00000000` symptom) until the port seeds `0x21DFC8â€“0x21DFE7` with the eight
pointers above. `hostgen`'s `data_refs.py` is a *checker* (it lists data-held function addresses
from the disc image and verifies the port has C there), not a seeder.

**Later:** `src/core/001638E8.c` (decomp `func_001638E8` â†’ PAL `0x163990`, currently unbound) uses
`D_21D940_` (trailing underscore) â€” no moved entry exists for that variant; add
`D_21D940_ = 0x0021D9C0` if that place is ever bound.

### 14. Seed implemented; launch blocked at the `0x460560` interior entry (2026-12-14)

**Seed is in.** `port/game/rac4-pal/host/entry.c` now writes the eight retail handler pointers
(`0x00163A28/AD0/A98/B68/AA0/B80/AC8/B88` + the two trailing words `0x3C`/`0x01`) to guest
`0x21DFC8â€“0x21DFEF` in `func_001574E8` before any game code runs (`seed_state_machine_tables`,
traced as `BOOT: seed state-machine tables`). The port builds clean (Clang + Ninja, hostgen
re-run); the `func_00000000` NULL dispatch is gone. The registrar/flag-writer rename (Â§13) is in
the build too â€” generated code now writes `0x0021DF40`/`0x0021DF50` (R region), and the decomp
reloc audit passes (45 relocations, 0 mismatches, 0 unresolved).

**Launch is blocked further in, at `0x460560`.** The game boots, seeds, draws video mode, then
**spins at 100% CPU** (8 s CPU per 8 s wall, memory flat at 150 MB, `--frames 600` never
completes) â€” a tight guest busy-loop, not a passive wait. The last thing it logs is an *indirect*
call: `call to code address 0x00460560, which no function of the port has (overlay -1)`. That call
comes from the ASM-translated `func_00460230` (`gen/asm_4.c:21868`, `OPENRAC_ASM_FRAME(2160)`):
it loads a function pointer from a table at ~`0x3D0780` (`0x3D0000+0x780+â€¦`) and dispatches it via
`openrac_guest_call_regs`. `0x460560` is **not a matched retail function start** â€” it is an
*interior* address (offset `+0x330`) of `func_00460230`, a secondary entry the game calls. The
port binds only the entry (`functions.c: {0x00460230u, func_00460230}`), so the interior call has
no function, returns nothing, and the game waits forever on the result the sub-routine never
produces. `func_00460230` is itself **nonmatching** (`map.tsv` status `none`, 0.00; the closest C
`nonmatching/core/func_00460230.c` is 1212 vs retail 1224 bytes, "Not part of the build") â€” the
port runs its ASM translation, which has no separate callable entry at `0x460560`.

**This is a regression vs the 2026-12-11 menu-stage boot** (`verify6_err.txt`: same `0x460560`
error, but the run continued â€” `func_0048F960`/`func_004E0638`/`func_00454140` were still no-C
no-ops there, it reached `func_00000000`, and ran 75 s CPU-active into the menu/data stage).
Since then: commit `a9aaa49` (0x163Axx handler bindings + moved data), external tsv rows binding
`func_0048F960â†’0x00490418` and `func_004E0638â†’0x004E1598` (now they *execute* instead of doing
nothing), and the Â§13 registrar rename + this seed. The seed is **not** the cause (it hangs with
the seed disabled too, and still before the state machine). The registrar rename only restored the
old R-region writes.

**Update (same day, after the Â§14 hypothesis):** the two tsv rows were removed â€” `func_0048F960`/
`func_004E0638` are back to no-C no-ops and the boot log now matches verify6 line-for-line â€” and the
`0x490418` duplicate binding they caused (alongside the real `func_00490418`, which owns that place)
is fixed. **The spin persists regardless**, so those rows were not the trigger. `a9aaa49`'s moved
data is also ruled out: `D_1D229C`/`D_21D940`/`D_0021DF40-58` are referenced only by the 0x163xxx
state-machine family, and the spin is before that family (no `func_00000000` even unseeded). The
remaining lead is the **2026-12-12 "Land" commit cluster** (`f5ec33a`â€¦`95f33ba`; e.g. `5b86c9d`
landed 19 main-image functions into `src/pal/core/`): these turned boot-path no-C no-op stubs into
*matched real code* that now executes. One of the newly-executing functions appears to do work
(likely VU0-related, after the `0x460560` call) that the port cannot complete, busy-waiting â€” while
verify6 (12-11, pre-Land) ran on into the menu/data stage. Pinning the exact function needs the guest
PC at spin time (cdb/profiler) or a bisect of the Land cluster; `4f1cd12` (a func_00460230 map row)
is bookkeeping only, not a cause.

**Next (advisor):** make `0x460560` callable â€” split `func_00460230` at its interior entry (matching
work; it is 12 bytes from matching) or bind the interior address â€” or establish what the VU0
busy-wait needs. A bisect of the changes since `verify6` would confirm the trigger. Run command
that reproduces: `openrac-rac4-pal.exe --data C:\Users\irish\Desktop\strata-ai\rac4pal-data
--frames 600 --skip-movies --no-card` (the `--data` path is the parent; the port appends
`iso_data/rac4`).

## 15. US baserom + overlays prereqs resolved; repo state notes (2026-12-16)

- US disc found on-machine and verified (§4 item 2); `baserom/us/` dumps pass
  `levels.py check` 49/0; `baserom/SCUS_974.65.elf` + `config/sections.txt` built;
  overlays at `R:\ratchet-overlays\us` with `private/overlays` junctioned;
  `baserom/SCUS_974.65.iso` symlinked (elevated mklink). Both links depend on `R:`.
- `config/functions.tsv` had been truncated to its header by an unfinished
  `gen_function_list.py` run (no `asm/nonmatchings/` source on this box); restored
  from HEAD (7,997 rows); both progress reports regenerated. `--check` still fails
  with 350 coverage problems — needs `tools/build.sh` + `match_map.py --write`.
- `audit_matches.py` ran 2026-12-16 (6,731 objects in `build/obj`); its output lists
  size-mismatch tails (L00/L01/L41); written to build/matches.json.
- `recgen_gl.py` is gated to R&C1 discs only (SCES-509.16 / SCUS-971.99); the
  `recgen_l*.log` in `rac4-rec-data` are failed runs. Deadlocked inputs there:
  `fn_bounds_us.tsv`, `stubs_us.txt`; dump trees staged into `rac4-rec-data\{us,pal}`.
- Issue #112 batch 10: 292 PAL-to-US conversions unclaimed on main / #112 / open PRs /
  hdglifezach's repo (collaborator note 2026-12-16); cross-reference pending.
