/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004E4F28 (src/levels/39_multiplayer_menu/L39_004E4970.c, GPL-3.0), the same code in both games. */


typedef struct S_004E4F28 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} S_004E4F28;

extern S_004E4F28 *func_L00_00521390(void);
extern void func_L00_00521308(S_004E4F28 *);

s32 func_L00_00521228(S_004E4F28 *arg0) {
    S_004E4F28 *obj = func_L00_00521390();

    func_L00_00521308(obj);
    *obj = *arg0;
    return 0;
}
