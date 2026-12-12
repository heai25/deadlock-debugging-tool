/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004F1BB8 (src/levels/39_multiplayer_menu/L39_004F1BB8.c, GPL-3.0), the same code in both games. */


/* OpenSSL 0.9.6 X509_STORE_get_by_subject (x509_lu.c), sk_num/sk_value inlined */
typedef struct { s32 num; void **data; } STACK_004F1BB8;
typedef struct { s32 cache; STACK_004F1BB8 *objs; STACK_004F1BB8 *get_cert_methods; } STORE_004F1BB8;
typedef struct { STORE_004F1BB8 *ctx; s32 current_method; } CTX_004F1BB8;
typedef struct { s32 type; void *ptr; } OBJ_004F1BB8;

extern OBJ_004F1BB8 *func_L00_0052DFA0(STACK_004F1BB8 *, s32, void *);
extern s32 func_L00_005421B8(void *, s32, void *, OBJ_004F1BB8 *);
extern void func_L00_00542298(OBJ_004F1BB8 *);

s32 func_L00_0052DEB8(CTX_004F1BB8 *vs, s32 type, void *name, OBJ_004F1BB8 *ret) {
    STORE_004F1BB8 *ctx = vs->ctx;
    void *lu;
    OBJ_004F1BB8 stmp, *tmp;
    s32 i, j;

    tmp = func_L00_0052DFA0(ctx->objs, type, name);

    if (tmp == 0) {
        for (i = vs->current_method; i < ctx->get_cert_methods->num; i++) {
            lu = ctx->get_cert_methods->data[i];
            j = func_L00_005421B8(lu, type, name, &stmp);
            if (j < 0) {
                vs->current_method = j;
                return j;
            } else if (j) {
                tmp = &stmp;
                break;
            }
        }
        vs->current_method = 0;
        if (tmp == 0)
            return 0;
    }

    ret->type = tmp->type;
    ret->ptr = tmp->ptr;

    func_L00_00542298(ret);

    return 1;
}
