/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "pal/menu_word_array.h"
/* Ported from rac3-decomp's func_L39_004DEF48 (src/levels/39_multiplayer_menu/L39_004DEB90.c, GPL-3.0), the same code in both games. */

typedef struct {
    long argl;
    s32 argp;
    void (*new_func)(void *, s32, WordArray **, s32, long, s32);
} E_004DEF48;
typedef struct { s32 n; E_004DEF48 **items; } T_004DEF48;

void func_L00_0051B248(T_004DEF48 *meth, void *obj, WordArray **ad) {
    s32 i;
    s32 n;
    E_004DEF48 *m;

    *ad = 0;
    if (meth != 0) {
        n = meth->n;
        for (i = 0; i < n; i++) {
            m = meth->items[i];
            if (m != 0 && m->new_func != 0) {
                m->new_func(obj, func_L00_0051B138(ad, i), ad, i, m->argl, m->argp);
            }
        }
    }
}