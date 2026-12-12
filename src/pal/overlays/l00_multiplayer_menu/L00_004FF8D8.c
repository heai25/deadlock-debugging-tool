/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004C35D8 (src/levels/39_multiplayer_menu/L39_004C3428.c, GPL-3.0), the same code in both games. */


typedef struct S_004C35D8_B {
    s32 f0;
} S_004C35D8_B;

typedef struct S_004C35D8_T {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1c[0x74];
    s32 f90;
    s32 f94;
    s32 f98;
    s32 f9C;
} S_004C35D8_T;

typedef struct S_004C35D8 {
    u8 pad0[0xDC];
    S_004C35D8_T *fDC;
    u8 padE0[8];
    long fE8;
} S_004C35D8;

extern s32 func_L00_004F8648(void *, void *, s32, s32, void *);
extern s32 func_L00_004F8690(void *, void *, s32, s32, s32, void *);
extern s32 func_L00_004F89C8(s32, s32, s32, s32, s32);
extern void func_L00_0051A3C8(void);

s32 func_L00_004FF8D8(S_004C35D8 *arg0, S_004C35D8_B *arg1) {
    S_004C35D8_T *t;
    s32 r;

    if (arg1 == 0 || arg1->f0 == 0) {
        return 0;
    }
    t = arg0->fDC;
    if (t->f98 != 0) {
        r = func_L00_004F8648(arg0, arg1, t->f98, t->f9C, &arg0->fE8);
    } else {
        r = func_L00_004F8690(arg0, arg1, t->f18, t->f90, t->f94, &arg0->fE8);
    }
    if (arg0->fE8 == 0x32) {
        func_L00_004F89C8(0x14, 0xD0, 0xC2, 0, 0);
    }
    if (r != 0) {
        func_L00_0051A3C8();
    }
    return r;
}
