/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DCD20 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    void *fC;
} S_004DCD20;

extern S_004DCD20 *func_L00_0051D3B0(void);
extern s32 func_L00_0051D460(s32);
extern void *func_L00_00526D68(void *, void *, s32);
extern void *func_L00_00519168(void *, void *, s32);
extern void func_L00_0051D500(S_004DCD20 *);
extern void func_L00_004F89C8(s32, s32, s32, s32, s32);

S_004DCD20 *func_L00_00519020(s32 type, S_004DCD20 **a, void *pp, s32 len) {
    S_004DCD20 *ret;
    s32 t;
    void *v;

    if (a == 0 || *a == 0) {
        ret = func_L00_0051D3B0();
        if (ret == 0) {
            func_L00_004F89C8(13, 155, 0x806, 0, 0);
            return 0;
        }
    } else {
        ret = *a;
    }
    ret->f4 = type;
    t = func_L00_0051D460(type);
    ret->f0 = t;
    switch (t) {
    case 6:
        v = func_L00_00526D68(0, pp, len);
        ret->fC = v;
        break;
    case 0x74:
        v = func_L00_00519168(0, pp, len);
        ret->fC = v;
        break;
    default:
        func_L00_004F89C8(13, 155, 0x8F, 0, 0);
        goto err;
    }
    if (v == 0) {
        func_L00_004F89C8(13, 155, 0x80D, 0, 0);
        goto err;
    }
    if (a != 0) {
        *a = ret;
    }
    return ret;
err:
    if (a == 0 || *a != ret) {
        func_L00_0051D500(ret);
    }
    return 0;
}
