# func_001634F0 — retail MIPS assembly, splat gp setting, m2c command

Prepared 2026-12-13 for verifying the address arithmetic around the PAL-port spin
(`func_001634A8` → `func_001634F0` → sound pump, and the `func_00000000 has no C` NULL-handler call).

## 1. Which function is which (file trap)

| Thing | Location |
|---|---|
| Decomp function `func_001634F0` (US name = US retail address) | `src/core/001634F0.c`, 736 B, 100.00 match (`config/us/map.tsv:1135`) |
| Its retail **PAL** place (where the port binds it) | `0x00163598` (`config/pal_port_executable_functions.tsv:110`, `config/pal/map.tsv:1135`) |
| Retail **PAL** disassembly of that state machine | `asm/pal/main/core_text/func_00163598.s` ← **the file you want** |
| ⚠️ `asm/pal/main/core_text/func_001634F0.s` | NOT this function — it's the unrelated 96-byte neighbour at PAL `0x1634F0` (decomp `func_00163448`). Don't grab it. |
| US retail ELF | not in this checkout (`baserom/` holds only `pal/`), so the only retail asm available is the PAL one — which is what the port runs anyway. |

## 2. splat `_gp` setting

**There is none.** `config/splat.yaml` sets no `_gp`/`gp` option anywhere (options are: basename,
target_path, base_path, compiler: EEGCC, platform: ps2, asm_path, src_path, build_path, asset_path,
disassemble_all, matchings_path, create_c_files, find_file_boundaries, disasm_unknown,
generate_asm_macros_files, symbol_addrs_path).

The game uses **absolute addressing**: every data reference in this function is a `lui`/`addiu`
absolute pair and `$gp` is never touched. Example from the asm:

```
lui   $v1, 0x22          # 0x00220000
addiu $s0, $v1, -0x2640  # state block = 0x0021D9C0
```

So there is no gp-relative base to mistranslate — the addresses below are absolute.

## 3. m2c command

Repo-documented form (CONTRIBUTING.md / docs/contributing/workflow.md):

```
venv/bin/python tools/ext/m2c/m2c.py -t mipsee-gcc-c asm/nonmatchings/.../func_XXXXXXXX.s
```

Exact command run for this function (Windows):

```
venv\Scripts\python.exe tools\ext\m2c\m2c.py -t mipsee-gcc-c asm\pal\main\core_text\func_00163598.s
```

Its full output is in section 6 below.

## 4. Address decode (retail PAL absolute addresses)

All from `lui $v, 0x22` + `addiu $v, $v, -NNNN`:

| Retail PAL address | Computed | US decomp symbol | Role in the state machine |
|---|---|---|---|
| `0x0021D9C0` | 0x220000−0x2640 | `D_21D940` (US 0x21D940, +0x80) | state block |
| `0x0021DFC8` | 0x220000−0x2038 | `D_0021DF40` (+0x88) | handler table A |
| `0x0021DFD0` | 0x220000−0x2030 | `D_0021DF48` (+0x88) | handler table C |
| `0x0021DFD8` | 0x220000−0x2028 | `D_0021DF50` (+0x88) | handler table B |
| `0x0021DFE0` | 0x220000−0x2020 | `D_0021DF58` (+0x88) | handler table D |

State block layout (offsets from the asm):

| Offset | Use |
|---|---|
| +0x00 | f32 accumulator (`lwc1`/`swc1`/`add.s` with the fparg0 saved in `$f20`) |
| +0x04 | state word (`D_21D940[1]`; values 0–4) |
| +0x08 | flag word (`D_21D940[2]`; bits 1, 4, 8 tested) |
| +0x0C | completion callback (`D_21D940[3]`) — called as `cb(arg, 0/1/2)` |
| +0x10 | callback argument (`D_21D940[4]`) |
| +0x14 | handler index (`D_21D940[5]`) |
| +0x20, +0x30 | the two arguments handed to every handler |

Handler dispatch (identical at all four call sites):

```
lw   $v1, 0x14($s0)        # index = block[0x14]
lui  $v0, 0x22             # table base (one of 0x21DFC8/D0/D8/E0)
addiu $v0, $v0, -NNNN
sll  $v1, $v1, 2           # 4-byte pointer stride
addu $v1, $v1, $v0
lw   $v0, 0x0($v1)         # handler = table[index]
jalr $ra, $v0              # called as handler(block+0x20, block+0x30)
addiu $a1, $s0, 0x30
```

The four tables sit 8 bytes apart (0x21DFC8, 0x21DFD0, 0x21DFD8, 0x21DFE0).

Other facts from the asm:
- Entry: `jal func_00157FA8` (sound pump; US decomp calls it `func_00157F98`) with `mov.s $f20, $f12` in the delay slot — fparg0 is preserved in `$f20` for the accumulator, not passed to the pump.
- `jal func_00126E20` with `$a0 = 0` in states 2 and 4 (the decomp's `func_00126E20(0)`).
- The function itself has **no loop**; the spin is in the caller `func_001634A8` (PAL 0x163550): `do { func_001634F0(0.0f); } while (func_00163928() != 0)`. A NULL handler that returns 0 (or does nothing) leaves the state word stuck, so `func_00163928()` never returns 0 and the pump loop spins forever.
- The decompiled C (`src/core/001634F0.c`) is a faithful 100%-matched rendering of this asm — states 0–4, the three flag bits, both callback paths and the table dispatch all correspond 1:1 (m2c draft in section 6 agrees). The `func_00000000 has no C` warning is therefore a **data-initialisation** gap (handler tables / callback not populated before this runs in the port), not an arithmetic error in this function.

## 5. Full retail PAL assembly — `asm/pal/main/core_text/func_00163598.s`

```asm
/* main core.text 0x00163598 */
glabel func_00163598
/* 163598 27BDFFC0 */ addiu       $sp, $sp, -0x40
/* 16359C E7B40030 */ swc1        $f20, 0x30($sp)
/* 1635A0 FFB00000 */ sd          $s0, 0x0($sp)
/* 1635A4 FFB30018 */ sd          $s3, 0x18($sp)
/* 1635A8 FFB10008 */ sd          $s1, 0x8($sp)
/* 1635AC FFB20010 */ sd          $s2, 0x10($sp)
/* 1635B0 FFBF0020 */ sd          $ra, 0x20($sp)
/* 1635B4 0C055FEA */ jal         func_00157FA8
/* 1635B8 46006506 */ mov.s       $f20, $f12
/* 1635BC 3C030022 */ lui         $v1, 0x22
/* 1635C0 2470D9C0 */ addiu       $s0, $v1, -0x2640
/* 1635C4 8E020004 */ lw          $v0, 0x4($s0)
/* 1635C8 14400021 */ bne         $v0, $zero, .L00163650
/* 1635CC 0060982D */ daddu       $s3, $v1, $zero
/* 1635D0 8E030008 */ lw          $v1, 0x8($s0)
/* 1635D4 30620001 */ andi        $v0, $v1, 0x1
/* 1635D8 10400016 */ beq         $v0, $zero, .L00163634
/* 1635DC 3C020022 */ lui         $v0, 0x22
/* 1635E0 8E030014 */ lw          $v1, 0x14($s0)
/* 1635E4 2442DFC8 */ addiu       $v0, $v0, -0x2038
/* 1635E8 26040020 */ addiu       $a0, $s0, 0x20
/* 1635EC 00031880 */ sll         $v1, $v1, 2
/* 1635F0 00621821 */ addu        $v1, $v1, $v0
/* 1635F4 8C620000 */ lw          $v0, 0x0($v1)
/* 1635F8 0040F809 */ jalr        $ra, $v0
/* 1635FC 26050030 */ addiu       $a1, $s0, 0x30
/* 163600 10400009 */ beq         $v0, $zero, .L00163628
/* 163604 24040001 */ addiu       $a0, $zero, 0x1
/* 163608 8E020008 */ lw          $v0, 0x8($s0)
/* 16360C 3C03FFFF */ lui         $v1, 0xFFFF
/* 163610 3463FFFE */ ori         $v1, $v1, 0xFFFE
/* 163614 00431024 */ and         $v0, $v0, $v1
/* 163618 AE040004 */ sw          $a0, 0x4($s0)
/* 16361C AE020008 */ sw          $v0, 0x8($s0)
/* 163620 1000000B */ beq         $zero, $zero, .L00163650
/* 163624 AE60D9C0 */ sw          $zero, -0x2640($s3)
.L00163628:
/* 163628 24020003 */ addiu       $v0, $zero, 0x3
/* 16362C 10000008 */ beq         $zero, $zero, .L00163650
/* 163630 AE020004 */ sw          $v0, 0x4($s0)
.L00163634:
/* 163634 30620004 */ andi        $v0, $v1, 0x4
/* 163638 50400006 */ beql        $v0, $zero, .L00163654
/* 16363C 2670D9C0 */ addiu       $s0, $s3, -0x2640
/* 163640 3C02FFFF */ lui         $v0, 0xFFFF
/* 163644 3442FFFB */ ori         $v0, $v0, 0xFFFB
/* 163648 00621024 */ and         $v0, $v1, $v0
/* 16364C AE020008 */ sw          $v0, 0x8($s0)
.L00163650:
/* 163650 2670D9C0 */ addiu       $s0, $s3, -0x2640
.L00163654:
/* 163654 24030001 */ addiu       $v1, $zero, 0x1
/* 163658 8E020004 */ lw          $v0, 0x4($s0)
/* 16365C 5443002F */ bnel        $v0, $v1, .L0016371C
/* 163660 2670D9C0 */ addiu       $s0, $s3, -0x2640
/* 163664 C660D9C0 */ lwc1        $f0, -0x2640($s3)
/* 163668 8E040008 */ lw          $a0, 0x8($s0)
/* 16366C 46140000 */ add.s       $f0, $f0, $f20
/* 163670 30820004 */ andi        $v0, $a0, 0x4
/* 163674 10400013 */ beq         $v0, $zero, .L001636C4
/* 163678 E660D9C0 */ swc1        $f0, -0x2640($s3)
/* 16367C 8E030014 */ lw          $v1, 0x14($s0)
/* 163680 3C020022 */ lui         $v0, 0x22
/* 163684 2442DFD8 */ addiu       $v0, $v0, -0x2028
/* 163688 26040020 */ addiu       $a0, $s0, 0x20
/* 16368C 00031880 */ sll         $v1, $v1, 2
/* 163690 00621821 */ addu        $v1, $v1, $v0
/* 163694 8C620000 */ lw          $v0, 0x0($v1)
/* 163698 0040F809 */ jalr        $ra, $v0
/* 16369C 26050030 */ addiu       $a1, $s0, 0x30
/* 1636A0 10400002 */ beq         $v0, $zero, .L001636AC
/* 1636A4 24020004 */ addiu       $v0, $zero, 0x4
/* 1636A8 AE020004 */ sw          $v0, 0x4($s0)
.L001636AC:
/* 1636AC 8E030008 */ lw          $v1, 0x8($s0)
/* 1636B0 3C02FFFF */ lui         $v0, 0xFFFF
/* 1636B4 3442FFFB */ ori         $v0, $v0, 0xFFFB
/* 1636B8 00621824 */ and         $v1, $v1, $v0
/* 1636BC 10000016 */ beq         $zero, $zero, .L00163718
/* 1636C0 AE030008 */ sw          $v1, 0x8($s0)
.L001636C4:
/* 1636C4 30820008 */ andi        $v0, $a0, 0x8
/* 1636C8 10400007 */ beq         $v0, $zero, .L001636E8
/* 1636CC 24030003 */ addiu       $v1, $zero, 0x3
/* 1636D0 3C02FFFF */ lui         $v0, 0xFFFF
/* 1636D4 3442FFF7 */ ori         $v0, $v0, 0xFFF7
/* 1636D8 AE030004 */ sw          $v1, 0x4($s0)
/* 1636DC 00821024 */ and         $v0, $a0, $v0
/* 1636E0 1000000D */ beq         $zero, $zero, .L00163718
/* 1636E4 AE020008 */ sw          $v0, 0x8($s0)
.L001636E8:
/* 1636E8 8E030014 */ lw          $v1, 0x14($s0)
/* 1636EC 3C020022 */ lui         $v0, 0x22
/* 1636F0 2442DFD0 */ addiu       $v0, $v0, -0x2030
/* 1636F4 26040020 */ addiu       $a0, $s0, 0x20
/* 1636F8 00031880 */ sll         $v1, $v1, 2
/* 1636FC 00621821 */ addu        $v1, $v1, $v0
/* 163700 8C620000 */ lw          $v0, 0x0($v1)
/* 163704 0040F809 */ jalr        $ra, $v0
/* 163708 26050030 */ addiu       $a1, $s0, 0x30
/* 16370C 10400002 */ beq         $v0, $zero, .L00163718
/* 163710 24020002 */ addiu       $v0, $zero, 0x2
/* 163714 AE020004 */ sw          $v0, 0x4($s0)
.L00163718:
/* 163718 2670D9C0 */ addiu       $s0, $s3, -0x2640
.L0016371C:
/* 16371C 24030002 */ addiu       $v1, $zero, 0x2
/* 163720 8E020004 */ lw          $v0, 0x4($s0)
/* 163724 5443001A */ bnel        $v0, $v1, .L00163790
/* 163728 2670D9C0 */ addiu       $s0, $s3, -0x2640
/* 16372C 8E030014 */ lw          $v1, 0x14($s0)
/* 163730 3C020022 */ lui         $v0, 0x22
/* 163734 2442DFE0 */ addiu       $v0, $v0, -0x2020
/* 163738 26040020 */ addiu       $a0, $s0, 0x20
/* 16373C 00031880 */ sll         $v1, $v1, 2
/* 163740 00621821 */ addu        $v1, $v1, $v0
/* 163744 8C620000 */ lw          $v0, 0x0($v1)
/* 163748 0040F809 */ jalr        $ra, $v0
/* 16374C 26050030 */ addiu       $a1, $s0, 0x30
/* 163750 5040000B */ beql        $v0, $zero, .L00163780
/* 163754 8E020008 */ lw          $v0, 0x8($s0)
/* 163758 0C049B88 */ jal         func_00126E20
/* 16375C 0000202D */ daddu       $a0, $zero, $zero
/* 163760 8E02000C */ lw          $v0, 0xC($s0)
/* 163764 50400009 */ beql        $v0, $zero, .L0016378C
/* 163768 AE000004 */ sw          $zero, 0x4($s0)
/* 16376C 8E040010 */ lw          $a0, 0x10($s0)
/* 163770 0040F809 */ jalr        $ra, $v0
/* 163774 0000282D */ daddu       $a1, $zero, $zero
/* 163778 10000004 */ beq         $zero, $zero, .L0016378C
/* 16377C AE000004 */ sw          $zero, 0x4($s0)
.L00163780:
/* 163780 AE000004 */ sw          $zero, 0x4($s0)
/* 163784 34420001 */ ori         $v0, $v0, 0x1
/* 163788 AE020008 */ sw          $v0, 0x8($s0)
.L0016378C:
/* 16378C 2670D9C0 */ addiu       $s0, $s3, -0x2640
.L00163790:
/* 163790 24030004 */ addiu       $v1, $zero, 0x4
/* 163794 8E020004 */ lw          $v0, 0x4($s0)
/* 163798 54430024 */ bnel        $v0, $v1, .L0016382C
/* 16379C 2670D9C0 */ addiu       $s0, $s3, -0x2640
/* 1637A0 8E030014 */ lw          $v1, 0x14($s0)
/* 1637A4 3C020022 */ lui         $v0, 0x22
/* 1637A8 2442DFD0 */ addiu       $v0, $v0, -0x2030
/* 1637AC 26110020 */ addiu       $s1, $s0, 0x20
/* 1637B0 00031880 */ sll         $v1, $v1, 2
/* 1637B4 26120030 */ addiu       $s2, $s0, 0x30
/* 1637B8 00621821 */ addu        $v1, $v1, $v0
/* 1637BC 0220202D */ daddu       $a0, $s1, $zero
/* 1637C0 8C620000 */ lw          $v0, 0x0($v1)
/* 1637C4 0040F809 */ jalr        $ra, $v0
/* 1637C8 0240282D */ daddu       $a1, $s2, $zero
/* 1637CC 10400016 */ beq         $v0, $zero, .L00163828
/* 1637D0 3C020022 */ lui         $v0, 0x22
/* 1637D4 8E030014 */ lw          $v1, 0x14($s0)
/* 1637D8 2442DFE0 */ addiu       $v0, $v0, -0x2020
/* 1637DC 0220202D */ daddu       $a0, $s1, $zero
/* 1637E0 00031880 */ sll         $v1, $v1, 2
/* 1637E4 00621821 */ addu        $v1, $v1, $v0
/* 1637E8 8C620000 */ lw          $v0, 0x0($v1)
/* 1637EC 0040F809 */ jalr        $ra, $v0
/* 1637F0 0240282D */ daddu       $a1, $s2, $zero
/* 1637F4 1040000B */ beq         $v0, $zero, .L00163824
/* 1637F8 24020003 */ addiu       $v0, $zero, 0x3
/* 1637FC 0C049B88 */ jal         func_00126E20
/* 163800 0000202D */ daddu       $a0, $zero, $zero
/* 163804 8E02000C */ lw          $v0, 0xC($s0)
/* 163808 50400007 */ beql        $v0, $zero, .L00163828
/* 16380C AE000004 */ sw          $zero, 0x4($s0)
/* 163810 8E040010 */ lw          $a0, 0x10($s0)
/* 163814 0040F809 */ jalr        $ra, $v0
/* 163818 24050002 */ addiu       $a1, $zero, 0x2
/* 16381C 10000002 */ beq         $zero, $zero, .L00163828
/* 163820 AE000004 */ sw          $zero, 0x4($s0)
.L00163824:
/* 163824 AE020004 */ sw          $v0, 0x4($s0)
.L00163828:
/* 163828 2670D9C0 */ addiu       $s0, $s3, -0x2640
.L0016382C:
/* 16382C 24030003 */ addiu       $v1, $zero, 0x3
/* 163830 8E020004 */ lw          $v0, 0x4($s0)
/* 163834 54430009 */ bnel        $v0, $v1, .L0016385C
/* 163838 DFB00000 */ ld          $s0, 0x0($sp)
/* 16383C 8E02000C */ lw          $v0, 0xC($s0)
/* 163840 50400005 */ beql        $v0, $zero, .L00163858
/* 163844 AE000004 */ sw          $zero, 0x4($s0)
/* 163848 8E040010 */ lw          $a0, 0x10($s0)
/* 16384C 0040F809 */ jalr        $ra, $v0
/* 163850 24050001 */ addiu       $a1, $zero, 0x1
/* 163854 AE000004 */ sw          $zero, 0x4($s0)
.L00163858:
/* 163858 DFB00000 */ ld          $s0, 0x0($sp)
.L0016385C:
/* 16385C DFB10008 */ ld          $s1, 0x8($sp)
/* 163860 DFB20010 */ ld          $s2, 0x10($sp)
/* 163864 DFB30018 */ ld          $s3, 0x18($sp)
/* 163868 DFBF0020 */ ld          $ra, 0x20($sp)
/* 16386C C7B40030 */ lwc1        $f20, 0x30($sp)
/* 163870 03E00008 */ jr          $ra
/* 163874 27BD0040 */ addiu       $sp, $sp, 0x40
```

## 6. m2c draft (output of the section-3 command)

```c
? func_00126E20(?);                                 /* extern */
? func_00157FA8();                                  /* extern */

void func_00163598(f32 fparg0) {
    ? (*temp_v0)(s32, ?);
    ? (*temp_v0_2)(s32, ?);
    ? (*temp_v0_3)(s32, ?);
    s32 temp_a0;
    s32 temp_v1;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s1;
    void *temp_s2;

    func_00157FA8();
    if ((void *)0x21D9C0->unk4 == 0) {
        temp_v1 = (void *)0x21D9C0->unk8;
        if (temp_v1 & 1) {
            if (*(0x21DFC8 + ((void *)0x21D9C0->unk14 * 4))((void *)0x21D9C0 + 0x20, (void *)0x21D9C0 + 0x30) != 0) {
                (void *)0x21D9C0->unk4 = 1;
                (void *)0x21D9C0->unk8 = (s32) ((void *)0x21D9C0->unk8 & 0xFFFFFFFE);
                (void *)0x21D9C0->unk0 = 0.0f;
            } else {
                (void *)0x21D9C0->unk4 = 3;
            }
        } else if (temp_v1 & 4) {
            (void *)0x21D9C0->unk8 = (s32) (temp_v1 & 0xFFFFFFFB);
        }
    }
    temp_s0 = (void *)0x220000 - 0x2640;
    if (*(0x220004 - 0x2640) == 1) {
        temp_a0 = *(0x220008 - 0x2640);
        (void *)0x21D9C0->unk0 = (f32) ((void *)0x21D9C0->unk0 + fparg0);
        if (temp_a0 & 4) {
            if (*(0x21DFD8 + (*(0x220014 - 0x2640) * 4))(temp_s0 + 0x20, temp_s0 + 0x30) != 0) {
                *(0x220004 - 0x2640) = 4;
            }
            *(0x220008 - 0x2640) = (s32) (*(0x220008 - 0x2640) & 0xFFFFFFFB);
        } else if (temp_a0 & 8) {
            *(0x220004 - 0x2640) = 3;
            *(0x220008 - 0x2640) = (s32) (temp_a0 & 0xFFFFFFF7);
        } else if (*(0x21DFD0 + (*(0x220014 - 0x2640) * 4))(temp_s0 + 0x20, temp_s0 + 0x30) != 0) {
            *(0x220004 - 0x2640) = 2;
        }
    }
    temp_s0_2 = (void *)0x220000 - 0x2640;
    if (*(0x220004 - 0x2640) == 2) {
        if (*(0x21DFE0 + (*(0x220014 - 0x2640) * 4))(temp_s0_2 + 0x20, temp_s0_2 + 0x30) == 0) {
            *(0x220004 - 0x2640) = 0;
            *(0x220008 - 0x2640) = (s32) (*(0x220008 - 0x2640) | 1);
        } else {
            func_00126E20(0);
            temp_v0 = *(0x22000C - 0x2640);
            if (temp_v0 == NULL) {
                *(0x220004 - 0x2640) = 0;
            } else {
                temp_v0(*(0x220010 - 0x2640), 0);
                *(0x220004 - 0x2640) = 0;
            }
        }
    }
    temp_s0_3 = (void *)0x220000 - 0x2640;
    if (*(0x220004 - 0x2640) == 4) {
        temp_s1 = temp_s0_3 + 0x20;
        temp_s2 = temp_s0_3 + 0x30;
        if (*(0x21DFD0 + (*(0x220014 - 0x2640) * 4))(temp_s1, temp_s2) != 0) {
            if (*(0x21DFE0 + (*(0x220014 - 0x2640) * 4))(temp_s1, temp_s2) != 0) {
                func_00126E20(0);
                temp_v0_2 = *(0x22000C - 0x2640);
                if (temp_v0_2 == NULL) {
                    *(0x220004 - 0x2640) = 0;
                } else {
                    temp_v0_2(*(0x220010 - 0x2640), 2);
                    *(0x220004 - 0x2640) = 0;
                }
            } else {
                *(0x220004 - 0x2640) = 3;
            }
        }
    }
    if (*(0x220004 - 0x2640) == 3) {
        temp_v0_3 = *(0x22000C - 0x2640);
        if (temp_v0_3 != NULL) {
            temp_v0_3(*(0x220010 - 0x2640), 1);
        }
        *(0x220004 - 0x2640) = 0;
    }
}
```