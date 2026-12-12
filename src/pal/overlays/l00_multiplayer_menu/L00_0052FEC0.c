/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004F3BC0 (src/levels/39_multiplayer_menu/L39_004F3390.c, GPL-3.0), the same code in both games. */


typedef struct ASN1_CTX_004F3BC0 {
    u8 *p;
    s32 eos;
    s32 error;
    s32 inf;
    s32 tag;
    s32 xclass;
    s64 slen;
    u8 *max;
    u8 *q;
    u8 **pp;
    s32 line;
} ASN1_CTX_004F3BC0;

typedef struct S_004F3BC0 {
    s32 f0;
    s32 f4;
    s32 f8;
} S_004F3BC0;

s32 func_L00_0052FEC0(void) {
    S_004F3BC0 *ret = 0;
    ASN1_CTX_004F3BC0 c;

    ret = (S_004F3BC0 *)func_L00_004FB1D8(12);
    if (ret == 0) {
        c.line = 0x42;
        func_L00_004F89C8(13, 215, 33, 0, 0);
        return 0;
    }
    if (!(ret->f0 = func_L00_005428D8())) {
        return 0;
    }
    if (!(ret->f4 = func_L00_00536790(3))) {
        return 0;
    }
    ret->f8 = 0;
    return (s32)ret;
}
