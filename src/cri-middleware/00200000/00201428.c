/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: FUN_00201428 @ 0x00201428 (16 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 0004aa877f1f2e3639f7ad2345b2d61bb68793e51511301e9c7fa1d16ffdd37f
 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef unsigned char byte;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef int bool;
#define true 1
#define false 0
#ifndef NULL
#define NULL ((void *)0)
#endif

void adxdec_set_key(s16 *a0, s16 a1, s16 a2, s16 a3) {
    a0[0x38 / 2] = a3;
    a0[0x34 / 2] = a1;
    a0[0x36 / 2] = a2;
}
