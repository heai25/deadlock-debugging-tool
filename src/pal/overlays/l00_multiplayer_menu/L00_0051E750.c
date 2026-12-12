/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004E2450 (src/levels/39_multiplayer_menu/L39_004E2440.c, GPL-3.0), the same code in both games. */


extern void func_L00_00538538(void *);
extern void func_L00_00539040(void *);
extern void func_L00_004FB228(void *);

struct C_004E24B8;

typedef struct S_004E2450 {
    u8 pad0[0xC];
    u8 p[0x14];
    u8 g[0x14];
    u8 pub[0x14];
    u8 priv[0x14];
    u8 pad5C[8];
    void *mont;
} S_004E2450;

typedef struct C_004E2450 {
    u8 pad0[8];
    S_004E2450 *dh;
} C_004E2450;

s32 func_L00_0051E750(struct C_004E24B8 *c) {
    C_004E2450 *ctx = (C_004E2450 *)c;
    S_004E2450 *dh;

    dh = ctx->dh;
    if (dh == 0) {
        return 0;
    }
    func_L00_00538538(dh->p);
    func_L00_00538538(dh->g);
    func_L00_00538538(dh->pub);
    func_L00_00538538(dh->priv);
    if (dh->mont != 0) {
        func_L00_00539040(dh->mont);
    }
    func_L00_004FB228(dh);
    return 0;
}
