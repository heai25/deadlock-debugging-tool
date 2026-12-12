#include "common.h"
/* Ported from rac3-decomp's func_003E6670 (src/frontbin/3E5DC0.c, GPL-3.0), the same code in both games. */


extern s32 *func_L00_006AC8D0(s32 *);
void *func_L00_0069BE48(void *p) {
    func_L00_006AC8D0((s32 *)p);
    func_00501A28(p);
    return p;
}
