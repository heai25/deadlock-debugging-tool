/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_005061D8 (src/levels/39_multiplayer_menu/L39_005061D8.c, GPL-3.0), the same code in both games. */


/* OpenSSL's X509_get_pubkey_parameters (old STACK with num/data fields read directly) */
typedef struct {
    s32 num;
    void **data;
} S_005061D8;
s32 func_L00_0051D360(void *);
void *func_L00_0052DBC0(void *);
s32 func_L00_0051D228(void *, void *);
void func_L00_004F89C8(s32, s32, s32, s32, s32);
s32 func_L00_005424E8(void *pkey, S_005061D8 *chain) {
    void *ktmp = 0;
    void *ktmp2;
    s32 i, j;

    if (pkey != 0 && !func_L00_0051D360(pkey)) {
        return 1;
    }
    for (i = 0; i < chain->num; i++) {
        ktmp = func_L00_0052DBC0(chain->data[i]);
        if (ktmp == 0) {
            func_L00_004F89C8(0xB, 0xDF, 0xA2, 0, 0);
            return 0;
        }
        if (!func_L00_0051D360(ktmp)) {
            break;
        } else {
            ktmp = 0;
        }
    }
    if (ktmp == 0) {
        func_L00_004F89C8(0xB, 0xDF, 0xA1, 0, 0);
        return 0;
    }
    for (j = i - 1; j >= 0; j--) {
        ktmp2 = func_L00_0052DBC0(chain->data[j]);
        func_L00_0051D228(ktmp2, ktmp);
    }
    if (pkey != 0) {
        func_L00_0051D228(pkey, ktmp);
    }
    return 1;
}
