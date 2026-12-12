/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_00517E58 (src/levels/39_multiplayer_menu/L39_00517888.c, GPL-3.0), the same code in both games. */


typedef struct {
    char _p0[0x30];
    s32 count;
    s32 f34;
    unsigned long *stack;
    s32 f3C;
    s32 f40;
    s32 f44;
    unsigned long regs[16];
} S_00517E58;

extern void *func_L00_004FB200(void *, s32, s32);

s32 func_L00_00554168(s32 a0, s32 *buf, s32 n) {
    S_00517E58 *p = (S_00517E58 *)a0;
    s32 i;
    if (p->count + n >= p->f34) {
        unsigned long *s = func_L00_004FB200(p->stack, (p->f34 * 8) | 6, p->f34 * 8);
        if (s == 0) {
            return 3;
        }
        p->stack = s;
        p->f34 += 6;
    }
    for (i = n - 1; i >= 0; i--) {
        if (buf[i] & 0x80) {
            p->stack[p->count++] = (buf[i] & 0x80) ? *(unsigned long *)((u8 *)p + (buf[i] & 0xF) * 8 + 0x48) : buf[i];
        }
    }
    return 0;
}
