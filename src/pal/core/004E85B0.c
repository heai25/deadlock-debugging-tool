/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_003A9150 (src/frontbin/3A9050.c, GPL-3.0), the same code in both games. */


extern s32 D_0021EE68;
extern s32 D_0021EE6C;
extern s32 D_00221410;
extern s32 D_00221414;
extern s32 D_00221418;
extern u8 D_00221F18[];
extern s32 D_00221F20;
extern s32 D_00221F28;
extern s32 D_00221F2C;

/* Ps2EeAs (retail's assembler) did not know these sizes and used lui/%lo;
   the size hints reproduce that with the file's own assembler. */
__asm__(".extern D_0021EE68, 16");
__asm__(".extern D_0021EE6C, 16");
__asm__(".extern D_00221414, 16");
__asm__(".extern D_00221418, 16");
__asm__(".extern D_00221F20, 16");
__asm__(".extern D_00221F28, 16");
__asm__(".extern D_00221F2C, 16");

void func_004E85B0(void) {
    s32 temp_a0;
    s32 temp_a2;
    s32 temp_t0;
    s32 temp_v1;

    temp_a2 = 1 - D_00221F2C;
    temp_t0 = *(s32 *)(D_00221F18 + (temp_a2 * 4));
    temp_v1 = (temp_t0 + D_00221F28) & 0xFFFFE000;
    D_00221F2C = temp_a2;
    temp_a0 = temp_v1 - D_0021EE68;
    D_00221F20 = temp_t0;
    D_00221414 = temp_v1 - D_0021EE6C;
    D_00221418 = temp_a0 - 0x2000;
    D_00221410 = temp_a0;
}
