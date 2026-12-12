/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004FA2A8 (src/levels/39_multiplayer_menu/L39_004F9FF8.c, GPL-3.0), the same code in both games. */


typedef struct {
    u8 *p;      /* 0x00 */
    s32 done;   /* 0x04 */
    s32 err;    /* 0x08 */
    s32 tag;    /* 0x0C */
    s32 cls;    /* 0x10 */
    s32 cons;   /* 0x14 */
    s64 len;    /* 0x18 */
    s32 f20;    /* 0x20 */
    s32 f24;    /* 0x24 */
    s32 *base;  /* 0x28 */
} S_004FA2A8;

extern s32 func_L00_00536118(S_004FA2A8 *, s64 *, s32 *, s32 *, s64);

s32 func_L00_005365B8(S_004FA2A8 *s, s64 *left) {
    u8 *start;

    start = s->p;
    s->tag = func_L00_00536118(s, &s->len, &s->cls, &s->cons, *left);
    if (s->tag & 0x80) {
        s->err = 6;
        return 0;
    }
    if (s->cls != 0x10) {
        s->err = 7;
        return 0;
    }
    *left -= s->p - start;
    if (s->f20 != 0 && *left < 0) {
        s->err = 8;
        return 0;
    }
    if (s->tag == 0x21) {
        s->len = *s->base + (s32)*left - (s32)s->p;
    }
    s->done = 0;
    return 1;
}
