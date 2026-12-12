/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004EF350 (src/levels/39_multiplayer_menu/L39_004ECE38.c, GPL-3.0), the same code in both games. */


extern char D_L00_004AF960[];
typedef struct S3_004EF350 { u8 pad[0x44]; u8 server_random[32]; u8 client_random[32]; } S3_004EF350;
typedef struct C_004EF350 { u8 pad[0x104]; s32 md5; s32 sha1; } C_004EF350;
typedef struct Sess_004EF350 { u8 pad[0x10]; s32 master_key_length; u8 master_key[48]; } Sess_004EF350;
typedef struct S_004EF350 {
    u8 pad[0x54];
    S3_004EF350 *s3;
    u8 pad58[0xB0 - 0x58];
    Sess_004EF350 *session;
    u8 padB4[0xDC - 0xB4];
    C_004EF350 *ctx;
} S_004EF350;

s32 func_L00_0052B650(S_004EF350 *s, u8 *km, u8 *tmp, s32 num) {
    u8 buf[32 * 2 + 20];

    __builtin_memcpy(buf, D_L00_004AF960, 13);
    __builtin_memcpy(&buf[13], s->s3->server_random, 32);
    __builtin_memcpy(&buf[13 + 32], s->s3->client_random, 32);
    return func_L00_0052B540(s->ctx->md5, s->ctx->sha1, (s32)buf, 13 + 32 * 2,
                             s->session->master_key, s->session->master_key_length,
                             km, tmp, num);
}
