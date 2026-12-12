#include "common.h"
/* Ported from rac3-decomp's func_L01_003EA648 (src/levels/shared/L01_003E5700.c, GPL-3.0), the same code in both games. */


extern void func_L00_0058FA10(u8 *);
extern void func_L00_0058F098(u8 *, f32 *, f32 *);
extern void func_L00_0058F330(u8 *, f32, f32);
extern void func_L00_0058DF50(u8 *);
extern void func_L00_005906D0(u8 *);
extern void func_L00_0058FB78(u8 *);

void func_L00_00590D90(u8 *a0) {
    f32 v[2];

    func_L00_0058FA10(a0);
    func_L00_0058F098(a0, &v[0], &v[1]);
    func_L00_0058F330(a0, v[0], v[1]);
    func_L00_0058DF50(a0);
    func_L00_005906D0(a0);
    func_L00_0058FB78(a0);
}
