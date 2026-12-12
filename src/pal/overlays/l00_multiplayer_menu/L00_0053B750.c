/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004FF440 (src/levels/39_multiplayer_menu/L39_004FF440.c, GPL-3.0), the same code in both games. */


typedef struct { char _p[0x10]; s32 f10; s32 f14; s32 f18; } S_004FF440;
extern void func_L00_00547A00(s32);
extern void func_L00_004FB228(void *);
s32 func_L00_0053B750(S_004FF440 *p) {
    func_L00_00547A00(p->f10);
    if (p->f14 != 0) func_L00_004FB228((void *)p->f14);
    if (p->f18 != 0) func_L00_004FB228((void *)p->f18);
    func_L00_004FB228(p);
    return 0;
}
