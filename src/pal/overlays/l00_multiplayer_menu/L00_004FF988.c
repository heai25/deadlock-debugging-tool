/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L01_003363E8 (src/levels/shared/L01_003355B8.c, GPL-3.0), the same code in both games. */


extern void func_L00_004FF9A8(u8 *m, s32 flag);
void func_L00_004FF988(void *a0) {
    ((void (*)(void *a0, s32 a1))func_L00_004FF9A8)(a0, 0);
}
