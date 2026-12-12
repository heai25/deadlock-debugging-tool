#include "common.h"
/* Ported from rac3-decomp's func_L01_00459EF0 (src/levels/shared/L01_004596E8.c, GPL-3.0), the same code in both games. */


extern s32 D_0021EE44;
extern s32 D_0021DE98;
extern s32 D_00221424;
extern void func_0045A200(s32);

void func_0047F868(void) {
    if ((u32)(D_0021EE44 - 3) < 2) {
        switch (D_0021DE98) {
        case 11:
            break;
        case 18:
        case 20:
        case 26:
        case 29:
            D_00221424 = 2;
            break;
        }
        func_0045A200(D_00221424);
    }
}
