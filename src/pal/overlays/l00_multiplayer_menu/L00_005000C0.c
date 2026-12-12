/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004C3DC0 (src/levels/39_multiplayer_menu/L39_004C3D60.c, GPL-3.0), the same code in both games. */


/* OpenSSL's SSL_shutdown (with an extra options bit 0x40000 that allows it during the handshake) */
typedef struct S_004C3DC0 S_004C3DC0;
typedef struct V_004C3DC0 {
    char _p0[0x24];
    s32 (*ssl_shutdown)(S_004C3DC0 *s);
} V_004C3DC0;
struct S_004C3DC0 {
    char _p0[0x8];
    V_004C3DC0 *method;
    char _pC[0x100 - 0xC];
    unsigned long options;
};
extern s32 func_L00_005011E0(S_004C3DC0 *);

s32 func_L00_005000C0(S_004C3DC0 *s) {
    if (s != 0 && (!(func_L00_005011E0(s) & 0x3000) || (s->options & 0x40000))) {
        return s->method->ssl_shutdown(s);
    }
    return 1;
}
