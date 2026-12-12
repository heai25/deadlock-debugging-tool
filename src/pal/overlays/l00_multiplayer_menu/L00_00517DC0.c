/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DBAC0 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */


typedef struct {
    s32 pad0[5];
    s32 unk14;
    s32 pad18;
    void **unk1C;
} S_004DBAC0;

extern void func_L00_0051B708(void *, void *, s32);
extern void func_L00_00519A78(void *, void *, u32);

s32 func_L00_00517DC0(S_004DBAC0 *a0, void *a1, s32 a2) {
    if (a0->unk14 == 3) {
        func_L00_0051B708(a0->unk1C, a1, a2);
    } else {
        func_L00_00519A78(a0->unk1C[1], a1, a2);
    }
    return 0;
}
