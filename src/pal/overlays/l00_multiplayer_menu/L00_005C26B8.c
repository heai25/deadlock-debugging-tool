#include "common.h"
/* Ported from rac3-decomp's func_L39_00595628 (src/levels/39_multiplayer_menu/L39_005953D8.c, GPL-3.0), the same code in both games. */


extern void func_L00_005C2000(void);
extern s32 func_L00_005C24C0(s16 c);

void func_L00_005C26B8(void *a0, void *a1) {
    u8 *src = a0;
    u8 *dst = a1;
    s32 n = 0;
    s32 c;
    s32 r;

    func_L00_005C2000();
    while (src[0] | src[1]) {
        c = (src[0] << 8) | src[1];
        r = func_L00_005C24C0(c);
        if (r & 0x8000) {
            dst[n++] = r >> 8;
            dst[n++] = r;
        } else {
            dst[n++] = r;
        }
        src += 2;
    }
    dst[n] = 0;
}
