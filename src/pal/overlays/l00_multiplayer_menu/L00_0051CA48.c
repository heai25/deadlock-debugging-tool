/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004E0748 (src/levels/39_multiplayer_menu/L39_004DF158.c, GPL-3.0), the same code in both games. */


/* OpenSSL add_hash (obj_dat.c) */
typedef struct {
    const char *sn;
    const char *ln;
    s32 nid;
    s32 length;
    u8 *data;
    s32 flags;
} O_004E0748;

typedef struct {
    s32 type;
    O_004E0748 *obj;
} A_004E0748;

extern unsigned long func_L00_004F9580(const char *);

unsigned long func_L00_0051CA48(void *pa) {
    A_004E0748 *ca = pa;
    O_004E0748 *a;
    s32 i;
    unsigned long ret = 0;
    u8 *p;

    a = ca->obj;
    switch (ca->type) {
    case 0:
        ret = a->length << 20;
        p = a->data;
        for (i = 0; i < a->length; i++)
            ret ^= p[i] << ((i * 3) % 24);
        break;
    case 1:
        ret = func_L00_004F9580(a->sn);
        break;
    case 2:
        ret = func_L00_004F9580(a->ln);
        break;
    case 3:
        ret = a->nid;
        break;
    }
    ret &= 0x3fffffff;
    ret |= ca->type << 30;
    return ret;
}
