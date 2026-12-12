/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004FC228 (src/levels/39_multiplayer_menu/L39_004FB668.c, GPL-3.0), the same code in both games. */


extern void func_L00_004FB228(void *p);

typedef struct S_004FC228 {
    void *f0;
    char _p4[0xC];
    s32 f10;
} S_004FC228;

void func_L00_00538538(void *arg0) {
    S_004FC228 *s = (S_004FC228 *)arg0;

    if (s == 0) {
        return;
    }
    if (s->f0 != 0 && !(s->f10 & 2)) {
        func_L00_004FB228(s->f0);
    }
    s->f10 |= 0x8000;
    if (s->f10 & 1) {
        func_L00_004FB228(s);
    }
}
