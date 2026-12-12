/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004F2118 (src/levels/39_multiplayer_menu/L39_004F1BB8.c, GPL-3.0), the same code in both games. */


/* OpenSSL 0.9.6 d2i_X509_bio (x_all.c): ASN1_d2i_bio(X509_new, d2i_X509, bp, x509) */
extern void *func_L00_005351C8(void *(*)(void), void *, void *, void *);
extern void *func_L00_00530A60(void);
extern void *func_L00_00530840();

void *func_L00_0052E418(void *bp, void *x509) {
    return func_L00_005351C8(func_L00_00530A60, func_L00_00530840, bp, x509);
}
