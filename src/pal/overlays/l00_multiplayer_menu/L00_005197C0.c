/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DD4C0 (src/levels/39_multiplayer_menu/L39_004DD378.c, GPL-3.0), the same code in both games. */


typedef struct S_004DD4C0 {
    s32 f0;
    s32 f4;
    void *f8;
    void *fC;
    s32 f10;
    s32 flags;
} S_004DD4C0;
extern s32 func_L00_0051F0D0(void *, void *, s32, s32, s32);
extern s32 func_L00_0051F240(void *, s32);

s32 func_L00_005197C0(void *arg0) {
    S_004DD4C0 *p = arg0;

    if (!(p->flags & 0x100)) {
        p->flags |= 0x100;
        func_L00_0051F0D0(p->fC, p->f8, p->f4, 0, 0);
    }
    return func_L00_0051F240(p->fC, 0) == 0;
}
