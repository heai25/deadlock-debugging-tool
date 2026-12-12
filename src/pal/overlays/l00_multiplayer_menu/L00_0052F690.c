/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004F3390 (src/levels/39_multiplayer_menu/L39_004F3390.c, GPL-3.0), the same code in both games. */


typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} S_004F3390;
extern S_004F3390 *func_L00_004FB1D8(s32);
extern s32 func_L00_004F89C8(s32, s32, s32, s32, s32);
extern s32 func_L00_00536790(s32);
extern s32 func_L00_005428D8(void);
extern s32 func_L00_00536DC0(void);
extern s32 func_L00_00530690(void);
extern s32 func_L00_0052FEC0(void);

S_004F3390 *func_L00_0052F690(void) {
    S_004F3390 *o = func_L00_004FB1D8(0x28);
    if (o == 0) {
        s32 err[12];
        err[11] = 0x76;
        func_L00_004F89C8(13, 204, 33, 0, 0);
        return 0;
    }
    o->f0 = 0;
    if (!(o->f4 = func_L00_00536790(2))) return 0;
    if (!(o->f8 = func_L00_005428D8())) return 0;
    if (!(o->fC = func_L00_00536DC0())) return 0;
    if (!(o->f10 = func_L00_00530690())) return 0;
    if (!(o->f14 = func_L00_00536DC0())) return 0;
    if (!(o->f18 = func_L00_0052FEC0())) return 0;
    o->f1C = 0;
    o->f20 = 0;
    o->f24 = 0;
    return o;
}
