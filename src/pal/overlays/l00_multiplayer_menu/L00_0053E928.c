/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_00502618 (src/levels/39_multiplayer_menu/L39_005013E0.c, GPL-3.0), the same code in both games. */

/* OpenSSL's DES_encrypt1 (DES_LONG is 64-bit here, SP tables via a global accessor) */
/* uses the file's S_00501B08 (same layout) and its func_L00_00517D08 declaration */
typedef struct S_00501B08 {
    u8 pad[0x240];
    u64 sp[8][64];
} S_00501B08;

extern S_00501B08 *func_L00_00517D08(void);

void func_L00_0053E928(u64 *data, void *ks, s32 enc) {
    u64 l, r, u, t;
    s32 i;
    u64 *s = ks;

    r = data[0];
    l = data[1];
    r = ((r >> 29) + (r << 3)) & 0xffffffffL;
    l = ((l >> 29) + (l << 3)) & 0xffffffffL;
    if (enc) {
        for (i = 0; i < 32; i += 8) {
            {
                S_00501B08 *g = func_L00_00517D08();
                u = r ^ s[i + 0];
                t = r ^ s[i + 0 + 1];
                t = (t >> 4) + (t << 28);
                l ^= g->sp[0][(u >> 2) & 0x3f] ^ g->sp[2][(u >> 10) & 0x3f] ^ g->sp[4][(u >> 18) & 0x3f] ^ g->sp[6][(u >> 26) & 0x3f]
                    ^ g->sp[1][(t >> 2) & 0x3f] ^ g->sp[3][(t >> 10) & 0x3f] ^ g->sp[5][(t >> 18) & 0x3f] ^ g->sp[7][(t >> 26) & 0x3f];
            }
            {
                S_00501B08 *g = func_L00_00517D08();
                u = l ^ s[i + 2];
                t = l ^ s[i + 2 + 1];
                t = (t >> 4) + (t << 28);
                r ^= g->sp[0][(u >> 2) & 0x3f] ^ g->sp[2][(u >> 10) & 0x3f] ^ g->sp[4][(u >> 18) & 0x3f] ^ g->sp[6][(u >> 26) & 0x3f]
                    ^ g->sp[1][(t >> 2) & 0x3f] ^ g->sp[3][(t >> 10) & 0x3f] ^ g->sp[5][(t >> 18) & 0x3f] ^ g->sp[7][(t >> 26) & 0x3f];
            }
            {
                S_00501B08 *g = func_L00_00517D08();
                u = r ^ s[i + 4];
                t = r ^ s[i + 4 + 1];
                t = (t >> 4) + (t << 28);
                l ^= g->sp[0][(u >> 2) & 0x3f] ^ g->sp[2][(u >> 10) & 0x3f] ^ g->sp[4][(u >> 18) & 0x3f] ^ g->sp[6][(u >> 26) & 0x3f]
                    ^ g->sp[1][(t >> 2) & 0x3f] ^ g->sp[3][(t >> 10) & 0x3f] ^ g->sp[5][(t >> 18) & 0x3f] ^ g->sp[7][(t >> 26) & 0x3f];
            }
            {
                S_00501B08 *g = func_L00_00517D08();
                u = l ^ s[i + 6];
                t = l ^ s[i + 6 + 1];
                t = (t >> 4) + (t << 28);
                r ^= g->sp[0][(u >> 2) & 0x3f] ^ g->sp[2][(u >> 10) & 0x3f] ^ g->sp[4][(u >> 18) & 0x3f] ^ g->sp[6][(u >> 26) & 0x3f]
                    ^ g->sp[1][(t >> 2) & 0x3f] ^ g->sp[3][(t >> 10) & 0x3f] ^ g->sp[5][(t >> 18) & 0x3f] ^ g->sp[7][(t >> 26) & 0x3f];
            }
        }
    } else {
        for (i = 30; i > 0; i -= 8) {
            {
                S_00501B08 *g = func_L00_00517D08();
                u = r ^ s[i - 0];
                t = r ^ s[i - 0 + 1];
                t = (t >> 4) + (t << 28);
                l ^= g->sp[0][(u >> 2) & 0x3f] ^ g->sp[2][(u >> 10) & 0x3f] ^ g->sp[4][(u >> 18) & 0x3f] ^ g->sp[6][(u >> 26) & 0x3f]
                    ^ g->sp[1][(t >> 2) & 0x3f] ^ g->sp[3][(t >> 10) & 0x3f] ^ g->sp[5][(t >> 18) & 0x3f] ^ g->sp[7][(t >> 26) & 0x3f];
            }
            {
                S_00501B08 *g = func_L00_00517D08();
                u = l ^ s[i - 2];
                t = l ^ s[i - 2 + 1];
                t = (t >> 4) + (t << 28);
                r ^= g->sp[0][(u >> 2) & 0x3f] ^ g->sp[2][(u >> 10) & 0x3f] ^ g->sp[4][(u >> 18) & 0x3f] ^ g->sp[6][(u >> 26) & 0x3f]
                    ^ g->sp[1][(t >> 2) & 0x3f] ^ g->sp[3][(t >> 10) & 0x3f] ^ g->sp[5][(t >> 18) & 0x3f] ^ g->sp[7][(t >> 26) & 0x3f];
            }
            {
                S_00501B08 *g = func_L00_00517D08();
                u = r ^ s[i - 4];
                t = r ^ s[i - 4 + 1];
                t = (t >> 4) + (t << 28);
                l ^= g->sp[0][(u >> 2) & 0x3f] ^ g->sp[2][(u >> 10) & 0x3f] ^ g->sp[4][(u >> 18) & 0x3f] ^ g->sp[6][(u >> 26) & 0x3f]
                    ^ g->sp[1][(t >> 2) & 0x3f] ^ g->sp[3][(t >> 10) & 0x3f] ^ g->sp[5][(t >> 18) & 0x3f] ^ g->sp[7][(t >> 26) & 0x3f];
            }
            {
                S_00501B08 *g = func_L00_00517D08();
                u = l ^ s[i - 6];
                t = l ^ s[i - 6 + 1];
                t = (t >> 4) + (t << 28);
                r ^= g->sp[0][(u >> 2) & 0x3f] ^ g->sp[2][(u >> 10) & 0x3f] ^ g->sp[4][(u >> 18) & 0x3f] ^ g->sp[6][(u >> 26) & 0x3f]
                    ^ g->sp[1][(t >> 2) & 0x3f] ^ g->sp[3][(t >> 10) & 0x3f] ^ g->sp[5][(t >> 18) & 0x3f] ^ g->sp[7][(t >> 26) & 0x3f];
            }
        }
    }
    data[0] = ((l >> 3) + (l << 29)) & 0xffffffffL;
    data[1] = ((r >> 3) + (r << 29)) & 0xffffffffL;
}
