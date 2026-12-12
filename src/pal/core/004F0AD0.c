#include "common.h"
/* Ported from rac3-decomp's func_003B0408 (src/frontbin/3B0048.c, GPL-3.0), the same code in both games. */


extern s32 func_004F1288(void);
extern void func_004F0E90(s32 *);
extern void func_004F1018(s32 *);
void func_004F0AD0(s32 *p) {
    if (p[0] != 0) {
        s32 t = p[1];
        if (t == 4) func_004F1288();
        else if (t == 2) func_004F0E90(p);
        else if (t == 3) func_004F1018(p);
    }
}
