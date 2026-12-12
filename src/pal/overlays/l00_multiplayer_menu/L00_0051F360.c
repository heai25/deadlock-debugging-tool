/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004E3060 (src/levels/39_multiplayer_menu/L39_004E3060.c, GPL-3.0), the same code in both games. */


extern void func_L00_00538538(void *);
extern void func_L00_00539040(void *);
extern void func_L00_004FB228(void *);

typedef struct E_004E3060 {
    char a[0x14];
} E_004E3060;

typedef struct S_004E3060 {
    char _p0[0x4];
    char f4[0x14];
    char f18[0x14];
    char f2C[0x14];
    s32 f40;
    E_004E3060 *f44;
    char _p48[0x8];
    void **f50;
    void *f54;
} S_004E3060;

typedef struct O_004E3060 {
    char _p0[0x8];
    S_004E3060 *f8;
} O_004E3060;

s32 func_L00_0051F360(O_004E3060 *arg0) {
    S_004E3060 *p = arg0->f8;
    s32 n;
    s32 i;

    if (p == 0) {
        return 0;
    }
    n = p->f40;
    func_L00_00538538(p->f4);
    func_L00_00538538(p->f18);
    func_L00_00538538(p->f2C);
    for (i = 0; i < n; i++) {
        func_L00_00538538(&p->f44[i * 3]);
        func_L00_00538538(&p->f44[i * 3 + 1]);
        func_L00_00538538(&p->f44[i * 3 + 2]);
        if (p->f50[i] != 0) {
            func_L00_00539040(p->f50[i]);
        }
    }
    if (p->f44 != 0) {
        func_L00_004FB228(p->f44);
    }
    if (p->f50 != 0) {
        func_L00_004FB228(p->f50);
    }
    if (p->f54 != 0) {
        func_L00_00539040(p->f54);
    }
    func_L00_004FB228(p);
    return 0;
}
