#include "common.h"
/* Ported from rac3-decomp's func_L01_00445AD0 (src/levels/shared/L01_004453B8.c, GPL-3.0), the same code in both games. */


extern s16 *D_0028C0E0[];
extern u8 *D_L01_00222E14;
extern f32 *func_00476F70(u8 *moby);

/* moby_group_count: counts a moby group's members (lists at 0x21DE20, the last entry's top bit
 * set) whose state (+0x20) is not negative and not state (-1 for any), only those with health
 * left (or no damage record) if alive is set; 0 for group -1 or 0xFF. */
s32 func_L01_00596438(s32 group, s32 state, s32 alive) {
    s16 *list;
    s16 *entry;
    s32 count;

    if (group == -1 || group == 0xFF) return 0;
    list = D_0028C0E0[group];
    count = 0;
    if (list == 0) return 0;
    entry = list;
    do {
        u8 *moby = (u8 *)(((*(u16 *)entry & 0x7FFF) << 8) + (s32)D_L01_00222E14);
        if ((s8)moby[0x20] >= 0 && (state == -1 || moby[0x20] != state)) {
            if (alive) {
                f32 *health = func_00476F70(moby);
                if (health == 0 || 0.0f < *health) count++;
            } else {
                count++;
            }
        }
    } while (*entry++ >= 0);
    return count;
}
