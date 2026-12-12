#include "common.h"
/* Ported from rac3-decomp's func_00389C48 (src/frontbin/382380.c, GPL-3.0), the same code in both games. */


extern s32 D_0021DAB0;
extern s32 D_00221F20;
extern u8 D_003DA5B0[];
extern u8 D_003DA620[];
extern void func_00453F30();
extern void func_004E8AB0();

s32 func_004498D8(s32 a, s32 b) {
    u8 *p;
    s32 h = D_0021DAB0 >> 8;

    if (b == 0x14) {
        func_00453F30(D_00221F20, D_003DA5B0, 0x70);
        D_0021DAB0 = D_0021DAB0 + 0x100;
    } else {
        func_00453F30(D_00221F20, D_003DA620, 0x70);
        D_0021DAB0 = D_0021DAB0 + 0x400;
    }

    p = (u8 *)D_00221F20;
    *(s32 *)(p + 0x64) = a;
    *(s16 *)(p + 0x24) = h;
    D_00221F20 = D_00221F20 + 0x70;
    func_004E8AB0();
    return h;
}
