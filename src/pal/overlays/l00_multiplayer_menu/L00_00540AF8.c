/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_005047E8 (src/levels/39_multiplayer_menu/L39_005047E8.c, GPL-3.0), the same code in both games. */


extern u8 D_L00_004A3118[];

/* OpenSSL's EVP_DecodeBlock */
s32 func_L00_00540AF8(u8 *t, u8 *f, s32 n) {
    s32 i, ret = 0, a, b, c, d;
    u64 l;

    while ((D_L00_004A3118[*f & 0x7F] == 0xE0) && (n > 0)) {
        f++;
        n--;
    }
    while ((n > 3) && ((D_L00_004A3118[f[n - 1] & 0x7F] | 0x13) == 0xF3)) {
        n--;
    }
    if (n % 4 != 0) {
        return -1;
    }
    for (i = 0; i < n; i += 4) {
        a = D_L00_004A3118[*(f++) & 0x7F];
        b = D_L00_004A3118[*(f++) & 0x7F];
        c = D_L00_004A3118[*(f++) & 0x7F];
        d = D_L00_004A3118[*(f++) & 0x7F];
        if ((a & 0x80) || (b & 0x80) || (c & 0x80) || (d & 0x80)) {
            return -1;
        }
        l = (((u64)a << 18) | ((u64)b << 12) | ((u64)c << 6) | ((u64)d));
        *(t++) = (u8)(l >> 16) & 0xFF;
        *(t++) = (u8)(l >> 8) & 0xFF;
        *(t++) = (u8)(l) & 0xFF;
        ret += 3;
    }
    return ret;
}
