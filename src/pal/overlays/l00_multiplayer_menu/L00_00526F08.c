/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004EAC08 (src/levels/39_multiplayer_menu/L39_004EAB38.c, GPL-3.0), the same code in both games. */


typedef struct S_004EAC08 {
    /* 0x00 */ s32 f0;
    /* 0x04 */ s32 f4;
    /* 0x08 */ s32 f8;
    /* 0x0C */ void *fC;
} S_004EAC08;

extern s32 func_L00_004FAFC0(s32, s32, char *, s32);
extern void *func_L00_0051F020(void);
extern s32 func_L00_0051F0D0(void *, s32, s32, s32, s32);
extern void func_L00_0051F068(void *);
extern char D_L00_004AE518[];

void *func_L00_00526F08(S_004EAC08 *a) {
    void *ret;

    if (a->fC == 0) {
        func_L00_004FAFC0(9, 9, D_L00_004AE518, 0x352);
        if (a->fC == 0) {
            ret = func_L00_0051F020();
            if (ret != 0) {
                if (func_L00_0051F0D0(ret, a->f8, a->f4, 0, 0) != 0) {
                    func_L00_0051F068(ret);
                    ret = 0;
                } else {
                    a->fC = ret;
                }
            }
        } else {
            ret = a->fC;
        }
        func_L00_004FAFC0(10, 9, D_L00_004AE518, 0x367);
    } else {
        ret = a->fC;
    }
    return ret;
}
