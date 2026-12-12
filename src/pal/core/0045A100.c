#include "common.h"
/* Ported from rac3-decomp's func_003E1370 (src/frontbin/3E1340.c, GPL-3.0), the same code in both games. */


/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 D_0021DEF4;
__asm__(".extern D_0021DEF4, 16");
extern void func_004E8758(s32);
extern void func_00458E88(void);
extern void func_004590E8(s32, s32, s32, s32, s32, s32);
extern void func_004F97D8(void);
/* same as func_003B6438 plus the call below */
void func_0045A100(void) {
    func_004E8758(1);
    func_00458E88();
    if (D_0021DEF4 != 0) {
        func_004590E8(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
    } else {
        func_004590E8(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
    }
    func_004F97D8();
}
