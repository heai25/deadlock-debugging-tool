/* Not matching yet: func_00460230: SIZE ours 1212 / retail 1224 (tools/try_func.py func_00460230 --diff). Not part of the build. */
/* agent beam best: matched_words=303, penalty=-12 (best-of-N, saved automatically). */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 state;
    u8 pad0[0xB3 - 0x04];
    s8 field_b3;
    u8 pad1[0xBD - 0xB4];
    s8 field_bd;
} T_171DB8;

typedef struct {
    s32 f00;
    u8 pad00[0x20 - 0x04];
    s32 f20;
    u8 pad24[0x40 - 0x24];
    s32 f40;
    u8 pad44[0x58 - 0x44];
    s32 f58;
    u8 pad5C[0x70 - 0x5C];
    s32 f70;
} T_1DFFFCE0;

typedef struct {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0x30 - 0x14];
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
} T_1DFFFD70;

extern u8 D_21DEF1;
extern s32 D_21DEF4;
extern s8 g_debug_flag;
extern s32 g_key_id;
extern u8 g_mode_flag;

extern T_171DB8 D_171DB8;
extern T_1DFFFCE0 D_1DFFFCE0;
extern T_1DFFFD70 D_1DFFFD70;
extern s32 D_1C2718;
extern s32 D_1C270C;
extern s32 D_1C271C;
extern u8 D_3D000760[];
extern s32 D_10000800;
extern s32 D_10000810;

extern void func_0011A9EC();
extern void func_00126E20(s32);
extern void func_00129D90();
extern void func_0012B300();
extern void func_0012C1B8();
extern void func_0012C648();
extern s32 func_0012CE00();
extern s32 func_0012CDB0();
extern void func_0012D420();
extern void func_0012D470();
extern void func_00131968();
extern void func_00131A08(s32, s32);
extern void func_001376B0();
extern void func_00137BB0();
extern s32 func_00139130(u64 *, u64 *);
extern void func_00139940();
extern void func_00139AE0();
extern void func_00159A30();
extern void func_00159A80();
extern void func_00159C90();
extern s32 func_001555C0();
extern s32 func_00155628();
extern void func_0043A5B0();
extern void func_00448050();
extern void func_004481E8();
extern void func_00448990();
extern void func_00448DC8();
extern void func_00453E20();
extern void func_00458E88();
extern void func_0045CF60();
extern void func_0045E850();
extern void func_0045FF18();
extern void func_00460210();
extern void func_004606F8();
extern void func_00461340();
extern void func_004614E0();
extern void func_00461588();
extern void func_004618C0();
extern void func_004618E8();
extern void func_004648C8();
extern void func_00466780();
extern void func_004693B0();
extern void func_0046A198();
extern void func_0046A500();
extern void func_00489970();
extern void func_004E3818();
extern void func_004E8378();
extern void func_004E8448();
extern void func_004E8560();
extern void func_004E8F90();
extern s32 func_00138E08(void *, s16, s16, s16, s32, s32, s16, s16);

void func_00460230(void)
{
    u8 stack_frame[0x830];
    u64 *buf = (u64 *)stack_frame;
    T_171DB8 *st = &D_171DB8;
    T_1DFFFCE0 *q = &D_1DFFFCE0;
    T_1DFFFD70 *r = &D_1DFFFD70;
    s32 one;
    s32 base;
    s32 rem;
    s32 idx;
    s32 w;
    s32 tail;
    s32 v;
    s32 key;

    func_00131968();
    func_00139AE0(1);
    g_debug_flag = (s8)0xFF;
    if (D_21DEF1 == 0) {
        D_21DEF4 = 0;
        st->field_b3 = 0;
    }

    func_00458E88();
    func_0046A198();
    func_00448990(1);
    func_00139940((void *)0x15FF99D8);
    func_004E8448();
    func_0045FF18();
    func_004E8448();
    func_004E8560();
    func_004E8F90();
    func_00448DC8();
    func_001376B0(0);
    func_00137BB0(0);

    while (func_0012CE00((void *)D_3D000760) == 0) {
    }
    while (func_0012CDB0() == 0) {
    }

    func_00129D90();
    one = 1;
    func_0012D420();
    func_0012C1B8();
    func_0012D470();
    func_0012C648();
    func_001376B0(0);
    func_00137BB0(0);
    func_00460210();
    func_0012B300();

    func_00159A30(0x3E8, 1, buf);
    st->state = one;
    func_00126E20(0);
    func_00466780(buf);
    func_004E8378((void *)0x10FFF1E0);
    func_00159A80((void *)0x1F207658);

    base = 0x1E9FA000 - (D_1C271C << 11);
    func_00159A30(D_1C2718 + D_1C270C, D_1C271C, (void *)base);
    func_0046A500((void *)base, 0x1000000);
    func_004618C0();
    func_00461340(0x1000000);
    func_004E3818();
    func_00489970();

    rem = one % 0x16;
    {
        s8 *p = (s8 *)0x170021E0;
        p[0xFE] = 0;
        p[0x260] = 0;
        p[0x263] = (s8)one;
        p[0x261] = (s8)one;
        *(s32 *)(p + 0x2C) = 0;
        *(s32 *)(p + 0x30) = rem;
    }
    func_0045E850(0x14BE);
    func_0011A9EC((void *)0x170022DE);
    func_00159C90();
    func_00137BB0(0);

    q->f70 = -1;
    r->f50 = 0x1E0000;
    r->f34 = 0x50000;
    r->f38 = 0xA0000;
    r->f3C = 0xC0000;
    r->f40 = 0xE0000;
    r->f44 = 0x110000;
    r->f48 = 0x1C0000;
    r->f4C = 0x1D0000;
    q->f00 = -1;
    r->f30 = 0;
    q->f20 = -1;
    q->f40 = -1;
    func_00137BB0(0);
    q->f58 = -1;

    func_004693B0();
    func_00448050();
    func_004481E8();
    func_004E8560();
    func_00137BB0(0);
    func_004648C8();

    tail = 0x24000000;
    if (D_21DEF1 == 0) {
        idx = func_001555C0() - 1;
        switch (idx) {
            case 0: st->field_bd = 2; break;
            case 1: st->field_bd = 4; break;
            case 2: st->field_bd = 3; break;
            case 3: st->field_bd = 5; break;
            case 4: st->field_bd = 0; break;
            default: st->field_bd = 0; break;
        }
    }

    if (D_21DEF1 == 0) {
        v = func_00155628();
        if (v == 1) {
            st->field_b3 = 1;
        } else if (v < 2) {
            if (v == 0) {
                st->field_b3 = 0;
            }
        } else if (v == 2) {
            st->field_b3 = 0;
        }
    }

    tail -= 0x5300;
    func_00453E20((void *)tail, (s32)0x80808080, 0x100);

    w = (r->f10 << 8) >> 16;
    func_00138E08(buf, w, 1, 0, 0, 0, 8, 8);
    func_00126E20(0);
    func_00139130(buf, (u64 *)tail);
    func_00131A08(0, 0);

    if (g_mode_flag != 0) {
        key = g_key_id;
        if (((u32)(key - 0x29) < 0xFu) ||
            ((u32)(key - 0x3D) < 0xFu) ||
            key == 0 ||
            key == 0x1A0A ||
            key == 0x25EC) {
            func_00461588(0x1000000);
        } else {
            func_004614E0(0x1000000);
        }
    } else {
        func_004618E8();
    }

    func_0043A5B0();
    func_004606F8(0);
    D_10000810 = 0x82;
    D_10000800 = 0;
    func_0045CF60((void *)0x23FFA900);
}
