/* cflags: @divpad */
#include "common.h"

/* decay a 33-tap gain history toward 1.0 and rescale its accumulator by the weighted mean */
typedef struct {
    f32 *f0;
    f32 f4;
    s16 f8;
} Type1;

void func_0014D738(s32 idx, Type1 *st) {
    s32 n;
    u32 m;
    f32 x;
    f32 sum;
    s32 i;
    s32 j;
    m = (u32)(idx & 0xFF);
    n = (s32)(m >> 3);
    x = st->f0[n];
    x = (x - 1.0f) * 0.96875f + 1.0f;
    st->f0[n] = x;
    sum = x;
    i = 0;
    if (n) {
        do {
            st->f0[i] = st->f0[i] * 0.96875f;
            sum = sum + st->f0[i];
            i = i + 1;
        } while (i < n);
    }
    j = n + 1;
    if (j < 33) {
        do {
            st->f0[j] = st->f0[j] * 0.96875f;
            sum = sum + st->f0[j];
            j = j + 1;
        } while (j < 33);
    }
    st->f4 = 0.0f;
    for (i = 0; i < 33; i++) {
        st->f4 = st->f4 + ((f32)i * st->f0[i]) / sum;
    }
    st->f4 = st->f4 * 8.0f;
    st->f8 = 0;
}