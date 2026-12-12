#include "common.h"
/* Ported from rac3-decomp's func_003C3800 (src/frontbin/3C3780.c, GPL-3.0), the same code in both games. */


/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 D_00221548;
__asm__(".extern D_00221548, 16");
__asm__(".extern D_0022154C, 16");
extern void func_0046D3C8(void);
extern void func_0046D9A8(void);
extern void func_0046D598(void);
extern void func_0046D780(void);
extern u8 *D_0022154C;
extern u8 D_00265E60[];
void func_0046DC20(void) {
    u8 *p;
    func_0046D3C8();
    func_0046D9A8();
    p = D_0022154C;
    if (D_00221548 != 0) {
        func_0046D598();
        p = (u8 *)D_0022154C;
    }
    if (p > D_00265E60) {
        func_0046D780();
    }
}
