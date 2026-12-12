/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004C4168 (src/levels/39_multiplayer_menu/L39_004C3E28.c, GPL-3.0), the same code in both games. */


typedef struct {
    char _p0[0x10];
    void *f10;
} S2_004C4168;
typedef struct {
    char _p0[0x60];
    void *f60;
    char _p64[0xDC - 0x64];
    S2_004C4168 *fDC;
} S_004C4168;

void *func_L00_00500468(S_004C4168 *arg0) {
    if (arg0 != 0 && arg0->f60 != 0) {
        return arg0->f60;
    }
    return arg0->fDC != 0 ? arg0->fDC->f10 : 0;
}
