/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004F1960 (src/levels/39_multiplayer_menu/L39_004F1960.c, GPL-3.0), the same code in both games. */


typedef struct S_004F1960 {
    s32 type;
    void *f4;
} S_004F1960;

extern s32 func_L00_00508B00(void *);
extern unsigned long func_L00_0052DB00(void *);

unsigned long func_L00_0052DC60(S_004F1960 *arg0) {
    if (arg0->type == 1) {
        return func_L00_0052DB00((void *)func_L00_00508B00(arg0->f4));
    }
    return 0;
}
