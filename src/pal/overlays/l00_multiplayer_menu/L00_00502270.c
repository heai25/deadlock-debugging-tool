/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004C5F70 (src/levels/39_multiplayer_menu/L39_004C5F70.c, GPL-3.0), the same code in both games. */


/* BEST: 22 diff. Retail uses 16-byte $s slots with a 0x40 frame (library-compiler layout) and different reg allocation; --flags=@ee29 untestable because the file's -fopt-stack is always passed. Body is otherwise structurally right. */
extern s32 func_L00_00502398(s32);
extern void func_L00_004F89C8(s32, s32, s32, s32, s32);

typedef struct S_004C5F70 {
    s32 pad0[15];
    u8 **p3C;
    s32 f40;
} S_004C5F70;

s32 func_L00_00502270(S_004C5F70 *arg0, s64 arg1, s32 arg2) {
    if (arg0->f40 == 0 && arg2 >= 3) {
        u8 *p = arg0->p3C[1];
        if (p[0] == 0) {
            func_L00_004F89C8(0x14, arg1, func_L00_00502398((p[1] << 8) | p[2]), 0, 0);
        }
    }
    if (arg2 < 0) {
        return arg2;
    }
    arg0->f40 += arg2;
    return 0;
}
