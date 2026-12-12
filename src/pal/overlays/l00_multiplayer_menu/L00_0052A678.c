/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004EE378 (src/levels/39_multiplayer_menu/L39_004ECE38.c, GPL-3.0), the same code in both games. */


/* OpenSSL 0.9.x SHA1_Final (sha_dgst.c, public source) */
typedef struct {
    u64 h0, h1, h2, h3, h4;
    u64 Nl, Nh;
    u64 data[16];
    s32 num;
    void (*block)();
} S_004EE378;

extern u8 D_L00_004A1AF8[];

void func_L00_0052A678(u8 *md, S_004EE378 *c) {
    s32 i, j;
    u64 l;
    u64 *p;
    u8 *cp = D_L00_004A1AF8;

    p = c->data;
    j = c->num;
    i = j >> 2;
    l = p[i];
    switch (j & 3) {
    case 0: l = ((u64)(*(cp++))) << 24;
    case 1: l |= ((u64)(*(cp++))) << 16;
    case 2: l |= ((u64)(*(cp++))) << 8;
    case 3: l |= ((u64)(*(cp++)));
    }
    p[i] = l;
    i++;
    if (c->num >= 56) {
        for (; i < 16; i++)
            p[i] = 0;
        c->block(c, p, 64);
        i = 0;
    }
    for (; i < 14; i++)
        p[i] = 0;
    p[14] = c->Nh;
    p[15] = c->Nl;
    c->block(c, p, 64);
    cp = md;
    l = c->h0; *(cp++) = (u8)((l >> 24) & 0xff); *(cp++) = (u8)((l >> 16) & 0xff); *(cp++) = (u8)((l >> 8) & 0xff); *(cp++) = (u8)(l & 0xff);
    l = c->h1; *(cp++) = (u8)((l >> 24) & 0xff); *(cp++) = (u8)((l >> 16) & 0xff); *(cp++) = (u8)((l >> 8) & 0xff); *(cp++) = (u8)(l & 0xff);
    l = c->h2; *(cp++) = (u8)((l >> 24) & 0xff); *(cp++) = (u8)((l >> 16) & 0xff); *(cp++) = (u8)((l >> 8) & 0xff); *(cp++) = (u8)(l & 0xff);
    l = c->h3; *(cp++) = (u8)((l >> 24) & 0xff); *(cp++) = (u8)((l >> 16) & 0xff); *(cp++) = (u8)((l >> 8) & 0xff); *(cp++) = (u8)(l & 0xff);
    l = c->h4; *(cp++) = (u8)((l >> 24) & 0xff); *(cp++) = (u8)((l >> 16) & 0xff); *(cp++) = (u8)((l >> 8) & 0xff); *(cp++) = (u8)(l & 0xff);
    c->num = 0;
}
