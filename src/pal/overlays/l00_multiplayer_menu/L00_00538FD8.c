/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004FCCC8 (src/levels/39_multiplayer_menu/L39_004FCB28.c, GPL-3.0), the same code in both games. */


extern void *func_L00_00517D08(void);

s32 func_L00_00538FD8(void *a0, s32 *a1) {
    s32 local;
    s32 *p = a1;
    void *obj = a0;
    s32 r;
    s32 (*f)(void) = *(s32 (**)(void))((char *)func_L00_00517D08() + 0xC);
    if (p == 0) {
        p = &local;
    }
    if (obj == 0) {
        obj = (void *)f();
    }
    r = (*(s32 (**)(void *, s32 *))((char *)obj + 0x10))(obj, p);
    if (r != 0) {
        return 0;
    }
    return *p;
}
