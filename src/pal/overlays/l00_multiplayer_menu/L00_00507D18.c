/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004CBA18 (src/levels/39_multiplayer_menu/L39_004CB730.c, GPL-3.0), the same code in both games. */


typedef struct S_004CBA18 {
    char pad0[0x44];
    s32 f44;
} S_004CBA18;

extern char D_L00_004ACE68[];
extern s32 func_L00_004FAFC0(s32, s32, char *, s32);
extern s32 func_L00_00507DA8(void *, void *);

s32 func_L00_00507D18(void *arg0, void *arg1_) {
    S_004CBA18 *arg1 = arg1_;
    s32 result;
    char *base;
    if (arg1 != 0 && arg1->f44 != 0) {
        base = D_L00_004ACE68;
        func_L00_004FAFC0(9, 0xC, base, 0x14B);
        result = func_L00_00507DA8(arg0, arg1);
        func_L00_004FAFC0(0xA, 0xC, base, 0x14D);
    } else {
        result = 0;
    }
    return result;
}
