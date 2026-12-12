#include "common.h"
/* Ported from rac3-decomp's func_003BDF40 (src/frontbin/3BDA58.c, GPL-3.0), the same code in both games. */


/* func_003BDF40: init the three globals of the "frontbin" state.
 *
 * The retail code addresses the first two through a lui/lo pair that the
 * assembler built from a plain symbol reference (`lui $at` +
 * `sw ..., %lo(sym)($at)`).  An unsized array would make gcc split the
 * address itself into a register it allocates ($v0/$a0).  So the two are
 * declared sized (gcc leaves the store to the assembler as one macro), with an
 * `.extern X, 16` hint before their first use, so the assembler expands the
 * macro with `lui $at`
 * (as SN's single-pass Ps2EeAs did for a global whose size it had not seen
 * yet).  D_002215EC is small data and is reached through $gp, as in retail. */

extern s32 D_002215E4;
extern s32 D_002215E8;
__asm__(".extern D_002215E4, 16");
__asm__(".extern D_002215E8, 16");
extern s32 D_002215EC;

void func_004F6088(void) {
    s32 v = -1;
    D_002215E4 = 0;
    D_002215E8 = v;
    D_002215EC = 0;
}
