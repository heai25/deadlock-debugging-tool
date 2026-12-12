/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004BCE40 (src/levels/39_multiplayer_menu/L39_004BCDE0.c, GPL-3.0), the same code in both games. */


typedef void (*Fn_4BCE40)(void *value, void *context);
typedef struct Node_4BCE40 {
    void *value;
    struct Node_4BCE40 *next;
} Node_4BCE40;
typedef struct {
    Node_4BCE40 **buckets;
    char pad[8];
    int count;
} Tab_4BCE40;

void func_L00_004F9140(Tab_4BCE40 *tab, Fn_4BCE40 fn, void *ctx) {
    int i;
    Node_4BCE40 *n;
    for (i = tab->count - 1; i >= 0; i--) {
        n = tab->buckets[i];
        while (n != 0) {
            void *v = n->value;
            n = n->next;
            fn(v, ctx);
        }
    }
}
