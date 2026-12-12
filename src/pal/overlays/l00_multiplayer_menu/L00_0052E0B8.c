/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004F1DB8 (src/levels/39_multiplayer_menu/L39_004F1BB8.c, GPL-3.0), the same code in both games. */


/* OpenSSL 0.9.6 X509_STORE_CTX_new (x509_vfy.c) */
extern void *func_L00_004FB1D8(s32);
extern s32 func_L00_004F89C8(s32, s32, s32, s32, s32);

void *func_L00_0052E0B8(void) {
    void *ctx;

    ctx = func_L00_004FB1D8(0x34);
    if (ctx == 0) {
        func_L00_004F89C8(0xB, 0xEA, 0x21, 0, 0);
    }
    return ctx;
}
