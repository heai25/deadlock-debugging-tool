#include "common.h"
/* Ported from rac2-decomp's level_count_active_records (src/levels/shared/L00_002FC7A0.c, GPL-3.0), the same code in both games. */


extern unsigned char *D_0022256C __attribute__((sda));
extern unsigned char *D_00222570 __attribute__((sda));
extern unsigned int D_0021DE40 __attribute__((sda));
extern unsigned int D_00222550 __attribute__((sda));

/* Counts the entries in a list of 256-byte records that are active up to the current limit, and stores the count. */
void func_L00_005DF8F0(void) {
    unsigned char *p;
    int seen = 0;

    D_00222550 = 0;
    for (p = D_0022256C; p < D_00222570; p += 256) {
        if ((p[32] >= 254 && *(unsigned int *)(p + 160) <= D_0021DE40) || seen) {
            D_00222550++;
            if (p[32] == 0xff)
                seen = 1;
        }
    }
}