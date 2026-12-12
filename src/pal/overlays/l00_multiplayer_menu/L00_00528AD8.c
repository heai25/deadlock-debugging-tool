/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004EC7D8 (src/levels/39_multiplayer_menu/L39_004EC7B8.c, GPL-3.0), the same code in both games. */


typedef struct VT_004EC7D8 {
    u8 pad[0x50];
    s32 (*fn)(void *);
} VT_004EC7D8;

s32 func_L00_00528AD8(void *a0) {
    return (*(VT_004EC7D8 **)((u8 *)a0 + 8))->fn(a0);
}
