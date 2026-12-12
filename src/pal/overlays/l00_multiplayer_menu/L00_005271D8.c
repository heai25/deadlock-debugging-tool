/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004EAED8 (src/levels/39_multiplayer_menu/L39_004EAED8.c, GPL-3.0), the same code in both games. */


/* log: v1 ssl3_send_finished shape */
typedef struct {
    u8 _p0[0x14];
    s32 (*final_finish_mac)(void *, s32, s32, s32, s32, u8 *);
} ENC_004EAED8;

typedef struct {
    u8 _p0[0x54];
    ENC_004EAED8 *ssl3_enc;
} METH_004EAED8;

typedef struct {
    u8 _p0[0xF8];
    s32 finish_dgst1;
    s32 finish_dgst2;
} S3_004EAED8;

typedef struct {
    s32 length;
    u8 *data;
} BUF_004EAED8;

typedef struct {
    u8 _p0[8];
    METH_004EAED8 *method;
    u8 _pC[0x30 - 0xC];
    s32 state;
    u8 _p34[0x3C - 0x34];
    BUF_004EAED8 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 _p48[0x54 - 0x48];
    S3_004EAED8 *s3;
} SSL_004EAED8;

extern s32 func_L00_00506480(void *, s32);

s32 func_L00_005271D8(SSL_004EAED8 *s, s32 a, s32 b, s32 sender, s32 slen) {
    u8 *p, *d;
    s32 i;
    unsigned long l;

    if (s->state == a) {
        d = s->init_buf->data;
        p = &d[4];

        i = s->method->ssl3_enc->final_finish_mac(s, s->s3->finish_dgst1, s->s3->finish_dgst2, sender, slen, p);
        if (i == 0) {
            return -1;
        }
        l = i;
        *(d++) = 0x14;
        d[0] = (u8)((l >> 16) & 0xff);
        d[1] = (u8)((l >> 8) & 0xff);
        d[2] = (u8)(l & 0xff);
        s->init_num = (s32)l + 4;
        s->init_off = 0;
        s->state = b;
    }
    return func_L00_00506480(s, 0x16);
}
