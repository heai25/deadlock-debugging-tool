/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DD340 (src/levels/39_multiplayer_menu/L39_004DD340.c, GPL-3.0), the same code in both games. */


typedef struct S_004DD340 {
    char _p0[0x4];
    s32 f4;
} S_004DD340;
extern s32 func_L00_00520BA8(s32, s32, s32, s32, s32, s32, s32);

s32 func_L00_00519640(void *arg0, s32 arg1, void *arg2, s32 arg3) {
    return func_L00_00520BA8(((S_004DD340 *)arg0)->f4, 0x12, arg1, 2, (s32)arg2, arg3, 0x12);
}
