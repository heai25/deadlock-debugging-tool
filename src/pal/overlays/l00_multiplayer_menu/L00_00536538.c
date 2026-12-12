/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004FA228 (src/levels/39_multiplayer_menu/L39_004F9FF8.c, GPL-3.0), the same code in both games. */


/* OpenSSL asn1_Finish, ee29 library code */
typedef struct {
    u8 *p;
    s32 eos;
    s32 error;
    s32 inf;
    s32 tag;
    s32 xclass;
    long slen;
} S_004FA228;

extern s32 func_L00_005468B0(u8 **, long);

s32 func_L00_00536538(S_004FA228 *c) {
    if ((c->inf == 0x21) && (!c->eos)) {
        if (!func_L00_005468B0(&c->p, c->slen)) {
            c->error = 9;
            return 0;
        }
    }
    if (((c->slen != 0) && !(c->inf & 1)) || ((c->slen < 0) && (c->inf & 1))) {
        c->error = 8;
        return 0;
    }
    return 1;
}
