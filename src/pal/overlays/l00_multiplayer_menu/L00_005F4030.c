#include "common.h"
/* Ported from rac3-decomp's func_L01_00456C20 (src/levels/shared/L01_00454728.c, GPL-3.0), the same code in both games. */


/* the roster: up to 64 {moby, team}, signed up each frame by enemy_roster_add */
extern s32 D_0021DE40;                     /* the frame counter */
extern s32 D_0021E7AC;                     /* the frame of the last swap */
extern s32 D_L00_0021E7A8;            /* mobys signed up this frame */
extern s32 D_L00_0021E7A4;                     /* mobys in the roster */
extern void *D_L00_002444C0[];                 /* the roster's mobys */
extern void *D_L00_002445C0[];        /* the mobys signed up this frame */

/* enemy_roster_swap: once a frame (from the hero's update), the mobys signed up become the
 * roster the target finder reads, and signing up starts again. */
void func_L00_005F4030(void) {
    s32 signed_up;
    s32 i;

    if (D_0021DE40 == D_0021E7AC) return;
    signed_up = D_L00_0021E7A8;
    D_0021E7AC = D_0021DE40;
    D_L00_0021E7A4 = 0;
    for (i = 0; i < signed_up; i++) {
        D_L00_002444C0[D_L00_0021E7A4] = D_L00_002445C0[D_L00_0021E7A4];
        D_L00_0021E7A4++;
    }
    D_L00_0021E7A8 = 0;
}
