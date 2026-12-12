#include "common.h"
/* Ported from rac3-decomp's func_003C6F90 (src/frontbin/3C6990.c, GPL-3.0), the same code in both games. */


unsigned long func_00470970(u8 *p, unsigned long a, unsigned long b, unsigned long c, unsigned long d) {
    register unsigned long shifted __asm__("$5") = a << 32;
    __asm__ volatile("" : "+r"(shifted));
    c <<= 8;
    d <<= 16;
    __asm__ volatile("" : "+r"(d));
    return *(unsigned long *)(p + 0x38) = shifted | b | c | d;
}
