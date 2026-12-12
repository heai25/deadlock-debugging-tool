/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DAF40 (src/levels/39_multiplayer_menu/L39_004DAF40.c, GPL-3.0), the same code in both games. */


typedef struct S_004DAF40 { char pad[0x24]; struct S_004DAF40 *next; struct S_004DAF40 *prev; } S_004DAF40;

S_004DAF40 *func_L00_00517240(S_004DAF40 *self, S_004DAF40 *child) {
    S_004DAF40 *tail;
    if (self == 0) return child;
    tail = self;
    while (tail->next != 0) tail = tail->next;
    tail->next = child;
    if (child != 0) child->prev = tail;
    func_L00_00517148((s32)self, 6, 0, 0);
    return self;
}
