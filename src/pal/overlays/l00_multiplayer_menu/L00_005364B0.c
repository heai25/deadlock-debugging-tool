/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004FA1A0 (src/levels/39_multiplayer_menu/L39_004F9FF8.c, GPL-3.0), the same code in both games. */


/* from OpenSSL's ASN1_object_size (public library code) */
s32 func_L00_005364B0(s32 constructed, s32 length, s32 tag) {
    s32 ret;

    ret = length;
    ret++;
    if (tag >= 31) {
        while (tag > 0) {
            tag >>= 7;
            ret++;
        }
    }
    if (length == 0 && constructed == 2) {
        ret += 2;
    }
    ret++;
    if (length > 127) {
        while (length > 0) {
            length >>= 8;
            ret++;
        }
    }
    return ret;
}
