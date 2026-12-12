/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004FB898 (src/levels/39_multiplayer_menu/L39_004FB668.c, GPL-3.0), the same code in both games. */


typedef struct BIO_004FB898 BIO_004FB898;
typedef struct {
    char _p0[0x14];
    s32 (*bgets)(BIO_004FB898 *, char *, s32);
} BIOMethod_004FB898;
struct BIO_004FB898 {
    BIOMethod_004FB898 *method;
    long (*callback)(BIO_004FB898 *, s32, const char *, s32, long, long);
    s32 f8;
    s32 init;
};


/* OpenSSL BIO_gets */
s32 func_L00_00537BA8(BIO_004FB898 *b, char *buf, s32 size) {
    long (*cb)(BIO_004FB898 *, s32, const char *, s32, long, long);
    s32 i;

    if (b == 0 || b->method == 0 || b->method->bgets == 0) {
        func_L00_004F89C8(32, 0x66, 0x6F, 0, 0);
        return -2;
    }
    cb = b->callback;
    if (cb != 0 && (i = (s32)cb(b, 5, buf, size, 0, 1)) <= 0) {
        return i;
    }
    if (!b->init) {
        func_L00_004F89C8(32, 0x66, 0x6E, 0, 0);
        return -2;
    }
    i = b->method->bgets(b, buf, size);
    if (cb != 0) {
        i = (s32)cb(b, 0x85, buf, size, 0, (long)i);
    }
    return i;
}
