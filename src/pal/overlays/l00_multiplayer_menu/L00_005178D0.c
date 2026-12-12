/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DB5D0 (src/levels/39_multiplayer_menu/L39_004DB168.c, GPL-3.0), the same code in both games. */


extern void *func_L00_0052FCF0(void *, u8 **, s32);
extern void *func_L00_0052FFA8(void *);
extern void func_L00_004F8720(void *);
extern void func_L00_004F87B0(void *);
extern void func_L00_0052FF40(void *);

void *func_L00_005178D0(void *unused, void **out, u8 **pp, s32 len) {
    void *x;
    void *r;

    x = func_L00_0052FCF0(0, pp, len);
    if (x == 0) {
        return 0;
    }
    r = func_L00_0052FFA8(x);
    if (out != 0 && r != 0) {
        if (*out != 0) {
            func_L00_004F8720(*out);
        }
        *out = r;
        func_L00_004F87B0(r);
    }
    func_L00_0052FF40(x);
    return r;
}
