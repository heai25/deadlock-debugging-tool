#include "common.h"
/* Ported from rac3-decomp's func_L01_00474968 (src/levels/shared/L01_00472C98.c, GPL-3.0), the same code in both games. */


extern s32 func_00453D20(void *p);
extern void func_004915B0(u8 *a0);
void func_L00_0061DB08(u8 *a0) {
    u8 *s1 = a0 + 48;
    if (s1 != 0) {
        if (((s32 (*)(u8 *a0))func_00453D20)(a0 + 10) != 0) {
            func_004915B0(a0);
        } else {
            (*(void (**)(u8 *, u8 *))(*(u8 **)(s1 + 4) + 20))(a0, s1);
        }
    }
}
