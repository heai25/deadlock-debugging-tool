/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_00501200 (src/levels/39_multiplayer_menu/L39_00501140.c, GPL-3.0), the same code in both games. */


typedef struct {
    u8 pad[0x10];
    s32 f10;
} S_00501200;
extern s32 func_L00_0053C3E0(void);
extern void *func_L00_00516C68(s32);
extern s32 func_L00_00517148(void *, s32, s32, s32);
extern s32 func_L00_005422D8(s32, void *);
extern void func_L00_00530B18(void *);
extern void *func_L00_0051D8D8(void *, s32, s32);
extern u64 func_L00_0051A420(void);
extern void func_L00_0051A3C8(void);
extern void *func_L00_0052E418(void *, s32);
extern void func_L00_00516DB0(void *);
s32 func_L00_0053D510(s32 arg0, s32 arg1, s32 arg2) {
    S_00501200 *ctx = (S_00501200 *)arg0;
    s32 ret = 0;
    void *in;
    s32 count = 0;
    void *x = 0;

    if (arg1 == 0)
        return 1;
    in = func_L00_00516C68(func_L00_0053C3E0());
    if (in == 0 || func_L00_00517148(in, 0x6C, 3, arg1) <= 0) {
        func_L00_004F89C8(0xB, 0xE0, 0x802, 0, 0);
        goto end;
    }
    if (arg2 == 1) {
        for (;;) {
            x = func_L00_0051D8D8(in, 0, 0);
            if (x == 0) {
                if ((s32)(func_L00_0051A420() & 0xFFF) == 0x6C && count > 0) {
                    func_L00_0051A3C8();
                    break;
                } else {
                    func_L00_004F89C8(0xB, 0xE0, 0x809, 0, 0);
                    goto end;
                }
            }
            if (func_L00_005422D8(ctx->f10, x) == 0)
                goto end;
            count++;
            func_L00_00530B18(x);
        }
        ret = count;
    } else if (arg2 == 2) {
        x = func_L00_0052E418(in, 0);
        if (x == 0) {
            func_L00_004F89C8(0xB, 0xE0, 0x80D, 0, 0);
            goto end;
        }
        ret = func_L00_005422D8(ctx->f10, x);
    } else {
        func_L00_004F89C8(0xB, 0xE0, 0x9A, 0, 0);
        goto end;
    }
end:
    if (x != 0)
        func_L00_00530B18(x);
    if (in != 0)
        func_L00_00516DB0(in);
    return ret;
}
