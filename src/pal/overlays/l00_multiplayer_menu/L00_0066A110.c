#include "common.h"
/* Ported from rac3-decomp's func_003DED18 (src/frontbin/3DED18.c, GPL-3.0), the same code in both games. */


extern u32 *D_L00_00222FE0;
extern u32 *D_L00_00222E68;
extern s32 D_L00_00222E70;
extern s32 D_L00_0021DAB0;
extern s32 func_L00_0066BCF0(s32);
extern void func_L00_0067CA78(void);
void func_L00_0066A110(void) {
    u32 *save = D_L00_00222FE0;
    s32 r;
    D_L00_00222FE0 += 4;
    D_L00_00222E68[0] = 0x20000000;
    D_L00_00222E68[1] = (u32)D_L00_00222FE0;
    D_L00_00222E68[2] = 0;
    D_L00_00222E68[3] = 0;
    r = func_L00_0066BCF0(D_L00_0021DAB0);
    func_L00_0067CA78();
    if (D_L00_00222E70 < r) { D_L00_00222E70 = r; }
    D_L00_00222FE0[0] = 0x20000000;
    D_L00_00222FE0[1] = (u32)(D_L00_00222E68 + 4);
    D_L00_00222FE0[2] = 0;
    D_L00_00222FE0[3] = 0;
    D_L00_00222FE0 += 4;
    save[0] = 0x20000000;
    save[1] = (u32)D_L00_00222FE0;
    save[2] = 0;
    save[3] = 0;
}
