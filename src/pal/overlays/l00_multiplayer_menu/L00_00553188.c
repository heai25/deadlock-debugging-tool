/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_00516E78 (src/levels/39_multiplayer_menu/L39_00516838.c, GPL-3.0), the same code in both games. */


typedef s32 (*H_00516E78)(void *, u32, s32, s32, s32);
typedef s32 (*F_00516E78)(void *, s32, long *, u32, u32, u32);

typedef struct {
    H_00516E78 *f0;
    u8 _p4[0x18 - 0x4];
    s32 f18;
    unsigned long *f1C;
    s32 f20;
    u8 _p24[0x48 - 0x24];
    long regs[16];
    s32 fC8;
    s32 fCC;
    u8 _pD0[0xE0 - 0xD0];
    long fE0;
} T_00516E78;

s32 func_L00_00553188(T_00516E78 *a0, s32 a1) {
    s32 r = 0;
    s32 trace;
    unsigned long *code;
    unsigned long ins;
    u32 op;

    a0->f20 = 0;
    trace = a0->fE0 & 2;
    code = a0->f1C;
    if (trace && a0->fC8 == 0) {
        trace = 0;
    }
    a0->fCC = a1;
    for (;;) {
        if (a0->f18 < a0->f20) {
            return 9;
        }
        if (trace && (r = ((F_00516E78)a0->fC8)(a0, a0->fCC, a0->regs, 0xFFFFFFFF, 0, 0)) != 0) {
            break;
        }
        ins = code[a0->f20++];
        if (ins == 0) {
            return r;
        }
        op = ins & 0xFF;
        r = a0->f0[op >> 4](a0, op & 0xF, (ins >> 8) & 0xFF, (ins >> 16) & 0xFF, (ins >> 24) & 0xFF);
        if (r != 0) {
            break;
        }
        if (op == 1) {
            break;
        }
    }
    return r;
}
