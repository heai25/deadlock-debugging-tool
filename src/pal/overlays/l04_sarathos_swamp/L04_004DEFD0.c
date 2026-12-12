#include "common.h"
/* Ported from rac3-decomp's func_L09_00407618 (src/levels/shared/L09_00407208.c, GPL-3.0), the same code in both games. */


extern void func_L04_004DEB40(u8 *);
void func_L04_004DEFD0(u8 *p) {
    func_L04_004DEB40(p);
    *(s16 *)(p + 0x7E) = 0;
}
