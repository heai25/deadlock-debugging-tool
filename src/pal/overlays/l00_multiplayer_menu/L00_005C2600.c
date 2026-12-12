#include "common.h"
/* Ported from rac3-decomp's func_L39_00595570 (src/levels/39_multiplayer_menu/L39_005953D8.c, GPL-3.0), the same code in both games. */


extern void func_L00_005C2000(void);
extern s32 func_00454A70(u8 *p, s32 off, s32 *out);
extern s32 func_L00_005C2468(s32 v);

void func_L00_005C2600(u8 *src, u8 *dst) {
    s32 tmp = 0;
    s32 i = 0;
    s32 o = 0;
    s32 r;

    func_L00_005C2000();
    if (src[0] != 0) {
        do {
            i += func_00454A70(src, i, &tmp);
            i++;
            r = func_L00_005C2468(tmp);
            dst[o] = r >> 8;
            o++;
            dst[o] = r;
            o++;
        } while (src[i] != 0);
    }
    dst[o] = 0;
    o++;
    dst[o] = 0;
}
