/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DBD20 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */


typedef struct {
    u8 pad[0x1C];
    void *f1C;
} S_004DBD20;
extern s32 func_L00_0051F328(void *, s32, s32, s32);
extern s32 func_L00_0051F270(void *, u8 *, u32 *, u32, s32, u32, s32);

s32 func_L00_00518020(S_004DBD20 *p, s32 in, u32 len, u8 *out, u32 *outlen) {
    u32 size;
    s32 ret;
    s32 i, j, k;

    if (p->f1C == 0) {
        ret = 0x2722;
    } else {
        ret = func_L00_0051F328(p->f1C, 0x103, 0, (s32)&size);
        if (ret == 0) {
            if (size != len) {
                ret = 0x2711;
            } else {
                ret = func_L00_0051F270(p->f1C, out, outlen, len, in, len, 0);
                if (ret != 0) {
                    ret = 0x2711;
                } else if (*outlen < size) {
                    k = len - *outlen;
                    j = *outlen - 1;
                    for (i = len - 1; i >= k; i--, j--) {
                        out[i] = out[j];
                    }
                    for (; i >= 0; i--) {
                        out[i] = 0;
                    }
                    *outlen = len;
                } else if (size < *outlen) {
                    ret = 0x2711;
                }
            }
        }
    }
    return ret;
}
