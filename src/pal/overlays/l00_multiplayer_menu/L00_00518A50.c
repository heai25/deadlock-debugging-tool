/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DC750 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */


extern void func_L00_0051AB28(void *);

s32 func_L00_00518A50(void *a0) {
    void **p = (void **)((char *)a0 + 0x1C);
    if (*p != 0) {
        func_L00_0051AB28(*p);
        *p = 0;
    }
    return 0;
}
