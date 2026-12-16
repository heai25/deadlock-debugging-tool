/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004C50B8 (src/levels/39_multiplayer_menu/L39_004C4F48.c, GPL-3.0), the same code in both games. */


/* OpenSSL ssl_set_cert(CERT *c, X509 *x) */
typedef struct {
    s32 type;
    char _p4[0x8];
    void *rsa;
} PKEY_004C50B8;
typedef struct {
    void *x509;
    PKEY_004C50B8 *privatekey;
} CPK_004C50B8;
typedef struct {
    char _p0[0x4];
    CPK_004C50B8 *key;
    s32 valid;
    char _pC[0x40 - 0xC];
    CPK_004C50B8 pkeys[5];
} CERT_004C50B8;

extern void *func_L00_004F80E0(void *);
extern s32 func_L00_00527A98(void *, void *);
extern void func_L00_005082C8(void *, void *);
extern void func_L00_0051A3C8(void);
extern s32 func_L00_00526EF0(void *);
extern s32 func_L00_004F86D8(void *, void *);
extern void func_L00_004F8720(void *);
extern void func_L00_004F7EA0(void *);
extern void func_L00_004F7FC0(void *);

s32 func_L00_005013B8(void *arg0, void *x) {
    CERT_004C50B8 *c = arg0;
    void *pkey;
    s32 i, ok = 0, bad = 0;

    pkey = func_L00_004F80E0(x);
    if (pkey == 0) {
        func_L00_004F89C8(0x14, 0xBF, 0x10C, 0, 0);
        return 0;
    }
    i = func_L00_00527A98(x, pkey);
    if (i < 0) {
        func_L00_004F89C8(0x14, 0xBF, 0xF7, 0, 0);
        return 0;
    }
    if (c->pkeys[i].privatekey != 0) {
        func_L00_005082C8(pkey, c->pkeys[i].privatekey);
        func_L00_0051A3C8();
        if (c->pkeys[i].privatekey->type == 6 &&
            (func_L00_00526EF0(c->pkeys[i].privatekey->rsa) & 1)) {
            ok = 1;
        } else if (!func_L00_004F86D8(x, c->pkeys[i].privatekey)) {
            if (i == 3 || i == 4) {
                i = (i == 3) ? 4 : 3;
                if (c->pkeys[i].privatekey == 0) {
                    ok = 1;
                } else {
                    if (!func_L00_004F86D8(x, c->pkeys[i].privatekey))
                        bad = 1;
                    else
                        ok = 1;
                }
            } else {
                bad = 1;
            }
        } else {
            ok = 1;
        }
    } else {
        ok = 1;
    }
    if (bad) {
        func_L00_004F8720(c->pkeys[i].privatekey);
        c->pkeys[i].privatekey = 0;
    }
    if (c->pkeys[i].x509 != 0)
        func_L00_004F7EA0(c->pkeys[i].x509);
    func_L00_004F7FC0(x);
    c->pkeys[i].x509 = x;
    c->key = &c->pkeys[i];
    c->valid = 0;
    return 1;
}
