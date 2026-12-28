/* memory/memory_swap: 0x00273c10 to 0x00274170. The grouping is well supported. */


#include "game/memory/memory_swap.h"

int memory_swap_block(char *arg0, char *arg1, unsigned arg2)
{
    int uVar1;
    int lVar2;
    unsigned uVar3;
    unsigned uVar4;

    uVar3 = arg2 | ((int)arg0 | (int)arg1);
    uVar4 = (unsigned)arg2;
    if ((uVar3 & 0xf) == 0) {
        uVar1 = memory_swap_quadwords((__int128 *)(int)arg0,(__int128 *)(int)arg1,(int)(int)(uVar4 >> 4));
        lVar2 = (int)((int)uVar1 << 4);
    }
    else if ((uVar3 & 7) == 0) {
        uVar1 = memory_swap_doublewords((long long *)(int)arg0,(long long *)(int)arg1,(int)(int)(uVar4 >> 3));
        lVar2 = (int)((int)uVar1 << 3);
    }
    else if ((uVar3 & 7) == 0) {
        uVar1 = memory_swap_doublewords_alt((long long *)(int)arg0,(long long *)(int)arg1,(int)(int)(uVar4 >> 3));
        lVar2 = (int)((int)uVar1 << 3);
    }
    else if ((uVar3 & 3) == 0) {
        uVar1 = memory_swap_words((int *)(int)arg0,(int *)(int)arg1,(int)(int)(uVar4 >> 2));
        lVar2 = (int)((int)uVar1 << 2);
    }
    else if ((uVar3 & 1) == 0) {
        uVar1 = memory_swap_halfwords((short *)(int)arg0,(short *)(int)arg1,(int)(int)(uVar4 >> 1));
        lVar2 = (int)((int)uVar1 << 1);
    }
    else {
        lVar2 = memory_swap_bytes((signed char *)(int)arg0,(signed char *)(int)arg1,arg2);
    }
    return lVar2;
}

int memory_swap_bytes(signed char *left, signed char *right, int count)
{
    int i;
    for (i = 0; i < count; ++i) {
        signed char tmp = *right;
        *right++ = *left;
        *left++ = tmp;
    }
    return i;
}

int memory_swap_words(int *left, int *right, int count)
{
    int i;
    for (i = 0; i < count; ++i) {
        int tmp = *right;
        *right++ = *left;
        *left++ = tmp;
    }
    return i;
}

int memory_swap_doublewords_alt(long long *left, long long *right, int count)
{
    long long original;
    int swapped = 0;
    if (swapped < count) {
        if (count > 8) {
            int limit = count - 8;
            do {
                original = right[0];
                right[0] = left[0];
                left[0] = original;
                original = right[1];
                right[1] = left[1];
                left[1] = original;
                original = right[2];
                right[2] = left[2];
                left[2] = original;
                original = right[3];
                right[3] = left[3];
                left[3] = original;
                original = right[4];
                right[4] = left[4];
                left[4] = original;
                original = right[5];
                right[5] = left[5];
                left[5] = original;
                original = right[6];
                right[6] = left[6];
                left[6] = original;
                original = right[7];
                right[7] = left[7];
                left[7] = original;
                right += 8;
                left += 8;
                swapped += 8;
            } while (swapped < limit);
        }
        if (swapped < count) {
            do {
                original = *right;
                *right++ = *left;
                *left++ = original;
                ++swapped;
            } while (swapped < count);
        }
    }
    return swapped;
}

int memory_swap_quadwords(__int128 *left, __int128 *right, int count)
{
    int i;
    for (i = 0; i < count; ++i) {
        __int128 tmp = *right;
        *right++ = *left;
        *left++ = tmp;
    }
    return i;
}

int memory_swap_halfwords(short *left, short *right, int count)
{
    int i;
    for (i = 0; i < count; ++i) {
        short tmp = *right;
        *right++ = *left;
        *left++ = tmp;
    }
    return i;
}

int memory_swap_doublewords(long long *left, long long *right, int count)
{
    long long original;
    int swapped = 0;
    if (swapped < count) {
        if (count > 8) {
            int limit = count - 8;
            do {
                original = right[0];
                right[0] = left[0];
                left[0] = original;
                original = right[1];
                right[1] = left[1];
                left[1] = original;
                original = right[2];
                right[2] = left[2];
                left[2] = original;
                original = right[3];
                right[3] = left[3];
                left[3] = original;
                original = right[4];
                right[4] = left[4];
                left[4] = original;
                original = right[5];
                right[5] = left[5];
                left[5] = original;
                original = right[6];
                right[6] = left[6];
                left[6] = original;
                original = right[7];
                right[7] = left[7];
                left[7] = original;
                right += 8;
                left += 8;
                swapped += 8;
            } while (swapped < limit);
        }
        if (swapped < count) {
            do {
                original = *right;
                *right++ = *left;
                *left++ = original;
                ++swapped;
            } while (swapped < count);
        }
    }
    return swapped;
}
