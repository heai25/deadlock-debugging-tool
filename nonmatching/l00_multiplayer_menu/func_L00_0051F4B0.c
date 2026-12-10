/* Not matching yet: BYTES 11/148 (tools/try_func.py func_L00_0051F4B0 --diff). Not part of the build.
 * Decoded 2026-12-10: jump table at 0x004AE310 (10 entries) maps case->block:
 *   1->0x51F9E4 (jal func_L00_0051F548), 2->0x51FA04 (func_L00_0051F968),
 *   3->0x51FA14 (func_L00_0051FAB8), 4->0x51F9F4 (jal 0x005202C0, unnamed in map),
 *   5-8->0x51FA34 (default block, return 2), 9->0x51FA24 (func_L00_0051FCB8),
 *   10->0x51F9E4 (func_L00_0051F548). Case map above matches retail except case 4
 *   (jal targets are reloc-masked, so the callee name cannot affect the byte diff).
 * Remaining gap: retail spills arg0 to $t4 (daddu in the beqz delay slot, reloaded
 * per case); SN ProDG spills to $a2 from every C form tried (inline arg0, local
 * copy) - 6 daddu words, 11 bytes. ee296 bloats the switch to 40 instrs vs retail
 * 37, so retail's shape is SN's. 5 refine iterations used; spill register not
 * reachable from C here. */
extern s32 func_L00_0051F548(s32);
extern s32 func_L00_0051FDC0(s32);
extern s32 func_L00_0051F968(s32);
extern s32 func_L00_0051FAB8(s32);
extern s32 func_L00_0051FCB8(s32);
s32 func_L00_0051F4B0(s32 arg0, s32 arg1) {
    switch (arg1) {
        case 1: return func_L00_0051F548(arg0);
        case 2: return func_L00_0051F968(arg0);
        case 3: return func_L00_0051FAB8(arg0);
        case 4: return func_L00_0051FDC0(arg0);
        case 9: return func_L00_0051FCB8(arg0);
        case 10: return func_L00_0051F548(arg0);
        default: return 2;
    }
}
