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
