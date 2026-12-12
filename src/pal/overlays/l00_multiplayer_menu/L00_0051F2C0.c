/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004E2FC0 (src/levels/39_multiplayer_menu/L39_004E2DD0.c, GPL-3.0), the same code in both games. */


typedef struct S_004E2FC0 S_004E2FC0;
typedef struct V_004E2FC0 {
    char _p0[0x10];
    s32 (*f10)(S_004E2FC0 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
} V_004E2FC0;
struct S_004E2FC0 {
    V_004E2FC0 *f0;
};

s32 func_L00_0051F2C0(S_004E2FC0 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return arg0->f0->f10(arg0, 8, arg1, arg2, arg3, arg4);
}
