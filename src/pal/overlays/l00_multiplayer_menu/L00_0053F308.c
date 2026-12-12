/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_00502FF8 (src/levels/39_multiplayer_menu/L39_005013E0.c, GPL-3.0), the same code in both games. */

extern void func_L00_0053E928(u64 *, void *, s32);

/* OpenSSL's DES_encrypt3 (DES_LONG is 64-bit here) */
void func_L00_0053F308(u64 *data, void *ks1, void *ks2, void *ks3) {
    u64 l, r, tt;

    l = data[0];
    r = data[1];
    tt = ((r >> 4) ^ l) & 0x0F0F0F0F; l ^= tt; r ^= tt << 4;
    tt = ((l >> 16) ^ r) & 0x0000FFFF; r ^= tt; l ^= tt << 16;
    tt = ((r >> 2) ^ l) & 0x33333333; l ^= tt; r ^= tt << 2;
    tt = ((l >> 8) ^ r) & 0x00FF00FF; r ^= tt; l ^= tt << 8;
    tt = ((r >> 1) ^ l) & 0x55555555; l ^= tt; r ^= tt << 1;
    data[0] = l;
    data[1] = r;
    func_L00_0053E928(data, ks1, 1);
    func_L00_0053E928(data, ks2, 0);
    func_L00_0053E928(data, ks3, 1);
    l = data[0];
    r = data[1];
    tt = ((r >> 1) ^ l) & 0x55555555; l ^= tt; r ^= tt << 1;
    tt = ((l >> 8) ^ r) & 0x00FF00FF; r ^= tt; l ^= tt << 8;
    tt = ((r >> 2) ^ l) & 0x33333333; l ^= tt; r ^= tt << 2;
    tt = ((l >> 16) ^ r) & 0x0000FFFF; r ^= tt; l ^= tt << 16;
    tt = ((r >> 4) ^ l) & 0x0F0F0F0F; l ^= tt; r ^= tt << 4;
    data[0] = l;
    data[1] = r;
}
