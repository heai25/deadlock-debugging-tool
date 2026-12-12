/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_006CD540 (src/levels/39_multiplayer_menu/L39_006CCE90.c, GPL-3.0), the same code in both games. */


typedef struct { u8 a; u8 p[3]; s32 b; } E_006CD540;
typedef struct { E_006CD540 e[2]; s32 c; u8 d; u8 q[7]; u8 f; } S_006CD540;
S_006CD540 *func_L00_0076B2E8(S_006CD540 *s) {
    s->e[0].a = 0; s->e[0].b = -1;
    s->e[1].a = 0; s->e[1].b = -1;
    s->c = -1;
    s->d = 0;
    s->f = 0;
    return s;
}
