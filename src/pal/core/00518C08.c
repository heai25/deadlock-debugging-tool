#include "common.h"
/* Ported from rac3-decomp's func_L39_00626910 (src/levels/shared/L39_00626910.c, GPL-3.0), the same code in both games. */


extern void func_00526068(void *, void *, void *, f32);
extern void func_00525FB8(void *, void *, void *, f32);
extern void func_00525E98(void *, void *, void *, f32);
extern void func_00525DE8(void *, void *, void *, f32);

void func_00518C08(void *arg0, void *arg1, s32 arg2, f32 arg3, f32 arg4)
{
    if (arg2 != 0) {
        func_00526068(arg0, arg1, arg1, arg3);
        func_00525FB8(arg0, arg1, arg1, arg4);
    } else {
        func_00525E98(arg0, arg1, arg1, arg3);
        func_00525DE8(arg0, arg1, arg1, arg4);
    }
}
