/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DBBF8 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */


extern s32 func_L00_0051F240(void *, s32);
extern s32 func_L00_0051F328(void *, s32, s32, s32);
extern s32 func_L00_0051F2C0(void *, u8 *, u32 *, u32, s32);

s32 func_L00_00517EF8(void *a0, u8 *buf, u32 *len) {
    u32 total;
    s32 ret;
    s32 i;
    s32 j;
    s32 shift;

    if (*(void **)((char *)a0 + 0x1C) == 0) {
        ret = 0x2722;
    } else {
        ret = func_L00_0051F240(*(void **)((char *)a0 + 0x1C), 0);
        if (ret == 0) {
            ret = func_L00_0051F328(*(void **)((char *)a0 + 0x1C), 0x103, 0, (s32)&total);
            if (ret == 0) {
                ret = func_L00_0051F2C0(*(void **)((char *)a0 + 0x1C), buf, len, total, 0);
                if (ret == 0) {
                    if (*len < total) {
                        shift = total - *len;
                        j = *len - 1;
                        for (i = total - 1; i >= shift; i--, j--) {
                            buf[i] = buf[j];
                        }
                        for (; i >= 0; i--) {
                            buf[i] = 0;
                        }
                        *len = total;
                    } else if (total < *len) {
                        ret = 0x2711;
                    }
                }
            }
        }
    }
    return ret;
}
