/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DDC00 (src/levels/39_multiplayer_menu/L39_004DD858.c, GPL-3.0), the same code in both games. */

/* OpenSSL's des_ede3_init_key (crypto/evp/e_des3.c) */
typedef struct {
    u64 ks[0x180 / 8];
} KS_004DDC00;

typedef struct {
    KS_004DDC00 ks1;
    KS_004DDC00 ks2;
    KS_004DDC00 ks3;
} EDE_004DDC00;

typedef struct {
    void *cipher;
    s32 encrypt;
    s32 buf_len;
    u8 oiv[32];
    u8 iv[32];
    u8 buf[32];
    s32 num;
    void *app_data;
    s32 key_len;
    EDE_004DDC00 *cipher_data;
} CTX_004DDC00;

typedef u8 DESCB_004DDC00[8];

extern void func_L00_00529138(void *, void *);

void func_L00_00519F00(CTX_004DDC00 *ctx, u8 *key, u8 *iv) {
    DESCB_004DDC00 *deskey = (DESCB_004DDC00 *)key;
    EDE_004DDC00 *dat = ctx->cipher_data;

    if (iv != 0) {
        __builtin_memcpy(&ctx->oiv[0], iv, 8);
    }
    __builtin_memcpy(&ctx->iv[0], &ctx->oiv[0], 8);
    if (deskey != 0) {
        func_L00_00529138(&deskey[0], &dat->ks1);
        func_L00_00529138(&deskey[1], &dat->ks2);
        dat->ks3 = dat->ks1;
    }
}
