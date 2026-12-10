# OpenRAC `rac4` (*Ratchet: Deadlocked*) Debug & Tooling Engineering Plan

**Target Repository:** `OpenRAC/OpenRAC` & `OpenRAC/rac4-decomp`  
**Target Game:** *Ratchet: Deadlocked* (`SCUS_974.65` NTSC-U / `SCES_532.85` PAL — `games/rac4`)  
**Audience:** AI Coding Assistant / Systems & Engine Developer  

---

## 1. Architectural Context & Objective

OpenRAC is a native C PC port of the PS2 *Ratchet & Clank* games built around a shared platform layer (`port/`), an asset extractor (`extractor/`), a decompilation source sync pipeline (`tools/sources.py`), a mod SDK (`sdk/`), and per-game modules (`games/rac1`, `games/rac2`, `games/rac3`, `games/rac4`).

While *Ratchet & Clank* (`rac1`) and *Going Commando* (`rac2`) already possess mature debugging hooks, **`games/rac4` (*Ratchet: Deadlocked*)** requires dedicated implementations of OpenRAC's host tooling, overlay extensions, asset validators, and decomp sync scripts.

### Primary Deliverables
1. **`games/rac4/host/tools.c` (`game_host.h` implementation):** Automated "Going Anywhere" warp, input injection, memory watch, and screenshot regression harness.
2. **`OPENRAC_OVERLAY` `rac4` Extensions (`port/overlay/`):** Squad/Bot AI (Merc & Green) visualizer, vehicle physics debug tab, and `rac4` Moby Picker struct decoders.
3. **Extractor & Asset Integrity Validator (`extractor/validate_rac4.py` / C CLI):** Verification for front-end archives, all 47 level WADs, and NTSC-U/PAL parity.
4. **Decomp Patch & Symbol Syncer (`tools/sync_rac4_decomp.py`):** Automated mapping of `OpenRAC/rac4-decomp` commits into `games/rac4/game.json` and `decomp-patches/`.
5. **Native & Luau SDK Debug Plugins (`sdk/examples/rac4_inspector/`):** Standalone hot-reloadable debug tools utilizing OpenRAC's C/C++ and Luau mod APIs.

---

## 2. Phase 1: `games/rac4/host/tools.c` ("Going Anywhere" Automation Harness)

OpenRAC uses `game_host.h` and `openrac_game_tools` (see `docs/port/DEBUGGING.md` and `RAC1_PAL_TESTING.md`) to boot directly into problem states without manual playthroughs.

### 2.1 File Layout
```text
games/rac4/
├── game.json
├── decomp-patches/
└── host/
    ├── host_rac4.c
    ├── tools.c          # <-- Implement openrac_game_tools for rac4
    └── tools.h
```

### 2.2 Required `openrac_game_tools` Capabilities
Implement the following hooks inside `games/rac4/host/tools.c` wired to `OPENRAC_*` environment variables and CLI script runners:

1. **Level & DreadZone Mission Warping (`OPENRAC_WARP`):**
   * Parse `OPENRAC_WARP="<level_id>:<mission_id>:<checkpoint_id>"` (covering all 47 *Deadlocked* levels, DreadZone Station hub, Battledome challenges, and vehicle missions).
   * Hook into `rac4`'s main state machine transition function to bypass front-end boot screens and trigger immediate level streaming.
2. **Player & Squad State Overrides (`OPENRAC_SPAWN`, `OPENRAC_LOADOUT`):**
   * Teleport Ratchet to `(x, y, z, yaw)` coordinates upon level load completion.
   * Unlock specified weapons, Alpha/Omega mods, armor tiers, and Merc/Green combat bot states for isolated testing.
3. **Deterministic Input Playback & Frame Stepping (`OPENRAC_INPUT_SCRIPT`, `OPENRAC_SHOT_BETWEEN`):**
   * Inject synthetic `PAD` controller bitmasks and analog stick values at exact frame numbers.
   * Integrate with `OPENRAC_SHOT_BETWEEN=<start_frame>:<end_frame>` and `OPENRAC_EXIT_AFTER=<frame>` to capture PNG frame dumps and exit cleanly for CI/regression diffs.
4. **Memory Watchpoints & State Diffing (`OPENRAC_WATCH`):**
   * Monitor registered `rac4` global addresses or Moby fields each frame and emit structured warnings to `stderr` whenever values violate invariants (e.g., `NaN` positions, out-of-bounds health, invalid state enum IDs).

---

## 3. Phase 2: `OPENRAC_OVERLAY` Extensions for *Deadlocked*

Extend OpenRAC's built-in modular overlay (`OPENRAC_OVERLAY=frame,renderer,memory,mobys,game,shaders,picker`) to support *Deadlocked*-specific gameplay systems.

### 3.1 `rac4` Moby Picker & Struct Inspector (`picker` & `mobys` tabs)
* Register `rac4`'s `Moby` header layout (position, rotation matrix, `oClass`, `state`, `subState`, `pUpdate`, `pVar` pointer) with the 3D raycast Moby Picker (`OPENRAC_OVERLAY=picker`).
* Add `oClass`-specific `pVar` decoders for high-priority *Deadlocked* entities:
  * Ratchet player controller struct
  * Combat Bots (Merc & Green AI state, target Moby UID, current command enum)
  * Vehicles (Landstalker, Hoverbike, Puma, Hovership velocity/suspension vectors)
  * DreadZone enemy spawners and dropships

### 3.2 Squad AI, Tether & Vehicle Debug Overlay (`OPENRAC_OVERLAY=rac4_ai`)
* **3D World Primitives:** Use OpenRAC's debug line/sphere renderer (`port/renderer`) to draw:
  * Combat bot navigation paths, node graphs, and revive/EMP tether radii.
  * Vehicle wheel raycasts, ground normals, and velocity vectors.
  * Weapon hitbox spheres and Alpha-mod AoE radii.
* **Live Probe Toggles (`game` tab):**
  * Expose `OPENRAC_DEBUG`, `OPENRAC_CAM_LOG`, `OPENRAC_PACING`, `OPENRAC_FPS`, and `OPENRAC_HITCH` as interactive checkboxes in the overlay so developers can toggle verbose logging mid-frame.

---

## 4. Phase 3: Asset & Front-End Integrity Validator (`extractor/`)

Recent OpenRAC updates added *Deadlocked* front-end extraction (`#1169`) and PAL *Ratchet: Gladiator* disc support (`#649`). Build an automated verification pass to ensure extracted assets never cause silent runtime heap corruption.

### 4.1 Implementation (`tools/validate_rac4_assets.py` or C CLI target)
1. **Archive & Table Verification:**
   * Parse extracted `rac4` directories and validate section headers, WAD offsets, and Insomniac LZ decompression sizes across the front end and all 47 levels.
2. **NTSC-U (`SCUS_974.65`) vs. PAL (`SCES_532.85`) Parity Audit:**
   * Cross-check level IDs, audio bank counts (`.bnk`/`.wad`), and localized string tables between NTSC-U and PAL extractions to flag missing or misaligned assets.
3. **Texture & HUD Map Check:**
   * Verify extracted HUD/minimap textures (`gray` and `yellow` maps) and CLUT palette dimensions against OpenRAC's renderer expectations (`docs/port/RENDERER.md`).

---

## 5. Phase 4: `rac4-decomp` Patch & Symbol Sync Tooling (`tools/`)

OpenRAC tracks upstream `OpenRAC/rac4-decomp` via pinned commits and ordered patch files in `games/rac4/decomp-patches/`.

### 5.1 Script Specification (`tools/sync_rac4_decomp.py`)
1. **Symbol & Function Diffing:**
   * Compare the pinned `rac4-decomp` commit against a target upstream commit/PR.
   * Parse newly matched C functions and global variables, outputting a ready-to-merge diff for `games/rac4/game.json`.
2. **Patch Conflict Dry-Run:**
   * Automatically test-apply every `.patch` file in `games/rac4/decomp-patches/` in sequence against the target `rac4-decomp` tree, reporting exact hunk conflicts and line offsets before updating the pin.
3. **32-bit vs. 64-bit Port Audit:**
   * Scan newly imported `rac4-decomp` C files for 64-bit portability hazards (`long` usage, pointer-to-`int` casts, raw MIPS address literals `0x00100000–0x01FFFFFF`) and flag them for manual fixup patches.

---

## 6. Phase 5: Native C & Luau Mod SDK Debug Plugins (`sdk/`)

Leverage OpenRAC's Mod SDK (`sdk/` & `openrac-mods`) to build non-invasive debug utilities that load dynamically without altering core engine binaries.

### 6.1 Native C Plugin (`sdk/examples/rac4_crash_guard/`)
* Register startup hooks via the C SDK to install:
  * **AddressSanitizer / UBSan** build preset integration (`CMakePresets.json` `dev-asan` profile).
  * Custom signal/SEH crash handler that queries OpenRAC's symbol map to print the active `rac4` function name, current level ID, and last updated Moby `oClass` on crash.

### 6.2 Luau Script Plugin (`sdk/examples/rac4_luau_console/`)
* Build a lightweight Luau debug console script using OpenRAC's sandboxed Luau API to:
  * Bind hotkeys for Free-Cam toggle, Invulnerability, Infinite Ammo/Bolts, and DreadZone challenge completion.
  * Dump current player/bot coordinates and camera matrices to a JSON file for reproducible bug reports.

---

## 7. Build Hardening & Sanitizer Configuration

Ensure the AI configures a dedicated debug build profile in `CMakePresets.json` for `rac4` development:
* **Compiler Flags (GCC/Clang):** `-O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined`
* **Compiler Flags (MSVC):** `/Od /Zi /fsanitize=address`
* **Graphics Validation:** Enable Vulkan Validation Layers (`VK_LAYER_KHRONOS_validation`) alongside RenderDoc frame capture hooks (`docs/port/RENDERER.md`) to catch invalid descriptor bindings or GS-to-Vulkan format mismatches immediately.

---

## 8. Execution & Verification Checklist for the AI

- [ ] **Step 1:** Inspect `games/rac1/host/tools.c` and `port/include/game_host.h` to mirror OpenRAC's exact host interface signatures in `games/rac4/host/tools.c`.
- [ ] **Step 2:** Implement `OPENRAC_WARP`, `OPENRAC_INPUT_SCRIPT`, and `OPENRAC_SHOT_BETWEEN` in `games/rac4/host/tools.c` and verify booting directly into *Deadlocked* Level 1 (DreadZone Station) and a combat mission.
- [ ] **Step 3:** Register `rac4` Moby structs with `OPENRAC_OVERLAY=picker` and verify clicking on Ratchet, Merc, and Green displays live coordinates and state IDs.
- [ ] **Step 4:** Add the `rac4_ai` 3D debug draw layer for bot tether radii and vehicle vectors.
- [ ] **Step 5:** Implement and run `tools/validate_rac4_assets.py` against both NTSC-U and PAL extracted directories.
- [ ] **Step 6:** Implement `tools/sync_rac4_decomp.py` and verify clean patch application across `games/rac4/decomp-patches/`.
- [ ] **Step 7:** Package the Native C Crash Guard and Luau Debug Console plugins under `sdk/examples/` and verify loading them at startup.
