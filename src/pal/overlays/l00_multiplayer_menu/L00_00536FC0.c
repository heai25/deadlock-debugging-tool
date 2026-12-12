/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004FACB0 (src/levels/39_multiplayer_menu/L39_004FACB0.c, GPL-3.0), the same code in both games. */

typedef struct {
    s32 num;
    u8 **data;
} S_004FACB0;

extern s32 func_L00_005364B0(s32 constructed, s32 length, s32 tag);
extern void func_L00_00536308(u8 **pp, s32 constructed, s32 length, s32 tag, s32 xclass);

/* OpenSSL i2d_ASN1_SET */
s32 func_L00_00536FC0(S_004FACB0 *a, u8 **pp, s32 (*func)(u8 *, u8 **), s32 ex_tag, s32 ex_class) {
    s32 ret = 0, r;
    s32 i;
    u8 *p;

    if (a == 0) {
        return 0;
    }
    for (i = a->num - 1; i >= 0; i--) {
        ret += func(a->data[i], 0);
    }
    r = func_L00_005364B0(1, ret, ex_tag);
    if (pp == 0) {
        return r;
    }
    p = *pp;
    func_L00_00536308(&p, 1, ret, ex_tag, ex_class);
    for (i = 0; i < a->num; i++) {
        func(a->data[i], &p);
    }
    *pp = p;
    return r;
}
