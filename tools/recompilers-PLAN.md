# rac4 recompiler-data plan (saved 2026-12-16)

## Goal
Use ratchet-gladiator-native's static recompiler (recgen) to fetch recompiled
per-function code for Ratchet 4 from our own disc image, adapt it into our rac4
build, and surface its useful tools/information in rac4-workbench.

## Assets
- Cloned under `strata-ai\recompilers\`: ps2-native-recomp (MIT), PS2Recomp
  (GPLv3), ratchet-gladiator-native (GPLv3).
- Licenses: only ps2-native-recomp is MIT — the only translator code that can be
  adapted into C without GPL obligations. gladiator-native's generated output is
  GPL-derived; keep that in mind before shipping anything adapted from it.
- `rac4pal-data\iso_data\rac4\disc.iso` matches gladiator-native's expected
  SCES-53285 image (4,420,075,520 B, SHA1 092b5cf23f309b8426cdec2b8a871da939c2bbf7).
- Pre-generated rec crates in-repo: `port\gen_gl\rec` (262 crates: boot + l1...).
  Bounds: `port\fn_bounds_gl.tsv` (13,575 functions).

## Running jobs (2026-12-16)
- `pwsh-73f4bb94f5214d07`: cargo build of dl-play (needs
  CMAKE_POLICY_VERSION_MINIMUM=3.5 for CMake 4).
- `pwsh-88b5e9d508d9437c`: recgen_gl.py --src iso against our disc.iso →
  `recompilers\rac4-rec-data`.

## In flight / next
1. DONE: `convert_gl_to_us.py` (decomp repo `build\crossport\`) → 6,559 US
   bounds + 3/4 stubs; only unmapped: `12a718 sceSifCallRpc` (IOP syscall
   import, no US main address by nature).
2. DONE: rac4-workbench **Recomp** tab (rec-crate browser, bounds counts,
   folder shortcuts); installed via install.ps1.
3. DONE: `dl-shot.exe` built (headless). `dl-play` blocked upstream:
   `play.rs` declares `mod cutscene_hold;` but the file is missing from main;
   tiny API (Hold::default/reset/update + inspect) → stub unblocks if needed.
4. BLOCKED: fresh recgen from our ISO — recgen_gl.py gates on SCES-50916 /
   SCUS-97199 images and a `SCES_509.16` boot ELF; our SCES-53285 disc fails
   both. Needs the disc-reader adapted (levels.py parses our disc records).
5. BLOCKED: split_entries.py needs an eeMemory.bin dump or a USA ELF; neither
   on disk (only PAL ELFs).
6. Audit result: no hardcoded PAL addresses in oracle_gl Rust literals (the
   0x00xxxx hits are generated-code immediates); hook addresses are data-driven
   (cold.rs read_hooks / COLD_HOOKS) and only gladiator_60hz_hooks.txt exists
   (skip per user). Nothing left to map except the syscall stub.
7. NEXT: adapt recompiled code into our build (mechanical Rust→C of rec output
   or use as matching reference); parked workbench items: Dependencies tab,
   WSL error (exists in no log on disk), Ghidra scan scope, progress-bar
   confirmation.

## Notes
- User's uncommitted decomp changes stay untouched.
- SternalJet merge lives on `combined`; menu landings on `batch/heai25-menu-land`.