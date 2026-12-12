# Rac4 launch plan — decomp → a launchable rebuilt binary

**Status:** set up 2026-12-12, paused for later. The user called *launch* the top
priority; this is the plan to pick up when work resumes. Nothing here has been
executed yet — it records the state and the route so a fresh session can start
cold.

---

## Where things stand (2026-12-12)

- **Decomp (PAL)** — `progress/pal/report.json`: **12,114 / 18,401 functions
  matched (65.8%), 32.67% of code.** Cross-port matching (rac2/rac3 donors) is
  **exhausted**: no further function is landable that way. Main image fully
  accounted for; the remaining level targets are fragments, DNAS near-misses, or
  reserved under issue #112.
- **6,692 functions have no C** (core 591, game 1,496, net 552, shared/overlay
  ~3,982, libm 39, libgcc 32). The very smallest entries are 4-byte splitter
  fragments, not real functions; the real targets are a grind.
- **DNAS cipher** — ported from rac3-decomp (`include/dnas.h`, `tools/dnas.py`)
  and verified against the RAC4 disc (a block round-trips exactly). The 6
  DNAS-protected level functions are **not** cross-port landable (their donor C
  is not byte-exact); details in `build/crossport/stuck_functions.md` (local).
- **Build state** — `build/obj` holds 11,533 compiled C objects; `tools/build.sh`
  compiles C only. `ee-ld` (linker) exists in the toolchain. **There is no linker
  script and no packer.**

## What "the game launches" actually requires

A launchable *rebuilt* binary is the decomp's own **open question #1**
(`docs/build/packed-executable.md`). In order it needs:

1. **Rebuild the full image** — every section (code **and** data) at its retail
   address.
2. **Link** (`ee-ld`) — place 11,500+ objects at exact retail addresses; compiled
   objects currently put each function at offset **0**, and every relocation must
   resolve.
3. **Pack** — LZO1X-style WAD compression, the 20 KB loader and WAD framing
   (`tools/unpack_wad.py` decodes it; nothing encodes it yet).
4. **Disc structure** — IOP image, DNAS/net files, assets, ISO9660 layout.

OpenRAC has not solved this in years. It is a large, uncertain engineering
effort — not a quick build, and more function-matching does not reach it.

## The three honest paths

1. **Build the launch pipeline** — the only path that yields a launchable rebuilt
   binary. Start with a proof-of-concept: link **one** section and byte-match it
   against retail, then scale to the full image + packing.
2. **Playable game today** — the retail disc (`SCES_532.85`) runs on an emulator,
   and the native PC port (`openrac-rac4-pal.exe`) already boots to the menu (see
   `rac4_workbench_handoff_plan.md` §10–11). If "launch" means "play it", this
   already exists.
3. **Keep decompiling** — land more of the 6,692 C-less functions. Foundational
   and steady, but slow, and it does not directly produce launch.

**Default if resumed with "launch is priority": path 1.**

## Path 1 — proof-of-concept steps

1. Extract one section's retail bytes (e.g. `core.text`) from `baserom/pal/main.elf`.
   **Caution:** `config/sections.txt` is the **NTSC** layout — confirm the PAL
   addresses before trusting it.
2. Decide how to fill the section's unmatched functions (retail bytes vs.
   `asm/pal` assembly vs. decompiling them).
3. Write a linker script placing the section's objects at the retail address.
4. Link with `ee-ld` and byte-compare against retail (masking relocated fields,
   as `tools/retail.py` does).
5. If one section matches: scale to all sections, then build the WAD packer +
   loader wrapper, then the disc structure.

## Key facts / pointers

- Sections: `config/sections.txt` (NTSC; PAL to be confirmed). Image format and
  the open questions: `docs/build/packed-executable.md`.
- Retail: `baserom/pal/{main.elf, frontbin.elf, SCES_532.85}` + 47 level ELFs.
  Disassembly: `asm/pal` (125,929 `.s` files).
- Linker: `toolchain/sn-prodg-3.01/usr/local/sce/ee/gcc/bin/ee-ld.exe`.
- Objects: `build/obj/*.o` (functions at offset 0; data referenced by
  retail-address symbols such as `D_00191F01`).
- DNAS tools (verified, committed): `include/dnas.h`, `tools/dnas.py`.