/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004EFFE8 (src/levels/39_multiplayer_menu/L39_004ECE38.c, GPL-3.0), the same code in both games. */


extern char D_L00_004AF9C8[] __attribute__((aligned(8)));
typedef struct S3_004EFFE8 { u8 pad[0x44]; u8 server_random[32]; u8 client_random[32]; } S3_004EFFE8;
typedef struct C_004EFFE8 { u8 pad[0x104]; s32 md5; s32 sha1; } C_004EFFE8;
typedef struct Sess_004EFFE8 { u8 pad[0x14]; u8 master_key[48]; } Sess_004EFFE8;
typedef struct S_004EFFE8 {
    u8 pad[0x54];
    S3_004EFFE8 *s3;
    u8 pad58[0xB0 - 0x58];
    Sess_004EFFE8 *session;
    u8 padB4[0xDC - 0xB4];
    C_004EFFE8 *ctx;
} S_004EFFE8;

/* OpenSSL's tls1_generate_master_secret */
s32 func_L00_0052C2E8(S_004EFFE8 *s, u8 *out, u8 *p, s32 len)
{
    u8 buf[13 + 32 * 2] __attribute__((aligned(8)));
    u8 buff[48];

    __builtin_memcpy(buf, D_L00_004AF9C8, 13);
    __builtin_memcpy(&buf[13], s->s3->client_random, 32);
    __builtin_memcpy(&buf[13 + 32], s->s3->server_random, 32);
    if (!func_L00_0052B540(s->ctx->md5, s->ctx->sha1, (s32)buf, 13 + 32 * 2, p, len,
                           s->session->master_key, buff, 48)) {
        return 0;
    }
    return 48;
}
