#include "common.h"
/* Ported from rac3-decomp's func_L40_00430100 (src/levels/shared/L40_00430068.c, GPL-3.0), the same code in both games. */


extern void func_0053DE58(s32 a0, void *a1, s32 a2);
extern s32 func_L01_006BA588(s32, s32, s32, s32);
void func_L41_00418398(s32 a0, s32 a1, u8 a2) {
    u8 buf[4];
    s32 h = func_L01_006BA588(a0, 1, 0, 0);
    buf[0] = a1;
    ((void (*)(s32, u8 *, s32))func_0053DE58)(h, buf, 1);
    buf[0] = a2;
    ((void (*)(s32, u8 *, s32))func_0053DE58)(h, buf, 1);
}
