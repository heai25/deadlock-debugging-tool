/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004CC510 (src/levels/39_multiplayer_menu/L39_004CC440.c, GPL-3.0), the same code in both games. */


extern void func_L00_00508780();
extern void func_L00_00508838(void *);

void func_L00_00508810(void *arg0, void (*arg1)(void *)) {
    func_L00_00508780(arg0, arg1);
    func_L00_00508838(arg0);
}
