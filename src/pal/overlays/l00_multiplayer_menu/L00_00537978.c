/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004FB668 (src/levels/39_multiplayer_menu/L39_004FB668.c, GPL-3.0), the same code in both games. */


typedef struct {
    s32 f0;
    void *f4;
} S_004FB668;

extern void func_L00_00535D98(void *);
extern void func_L00_005367F8(void *);

void func_L00_00537978(S_004FB668 *p) {
    void *h;
    if (p != 0) {
        h = p->f4;
        if (h != 0) {
            switch (p->f0) {
            case 6:
                func_L00_00535D98(h);
                break;
            case 2: case 3: case 4:
            case 0x10: case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17:
            case 0x18: case 0x19: case 0x1A: case 0x1B: case 0x1C:
            case 0x1E:
            case 0x102:
                func_L00_005367F8(p->f4);
                break;
            }
            p->f0 = 0;
            p->f4 = 0;
        }
    }
}
