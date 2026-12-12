#include "common.h"
/* Ported from rac3-decomp's func_L39_0055DC30 (src/levels/shared/L39_0055D7F8.c, GPL-3.0), the same code in both games. */


extern s32 func_L01_006BA588(s32 a0, s32 a1, s32 a2, s32 a3);
typedef struct {
    u8 pad0[0x55];
    u8 b55;
} S_55D1B8;

extern S_55D1B8 *func_L01_006BA5F0(s32 a0, s32 a1, s32 a2);
extern void func_L41_00615B60(S_55D1B8 *p);

void func_L41_003DA488(s32 a0) {
    S_55D1B8 *p;
    ((void (*)(s32 a0, s32 a1, s32 a2, s32 a3))func_L01_006BA588)(a0, 1, 0, 250);
    p = func_L01_006BA5F0(a0, 2, 0);
    if (p != 0 && p->b55 != 0) {
        func_L41_00615B60(p);
    }
}
