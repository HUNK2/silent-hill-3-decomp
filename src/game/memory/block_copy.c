/* memory/block_copy: 0x001307e0 to 0x00130bb0. The grouping is well supported. */


#include "game/memory/block_copy.h"

int memory_copy_block(char *arg0, char *arg1, unsigned arg2)
{
    int uVar1;
    int lVar2;
    unsigned uVar3;
    unsigned uVar4;

    uVar3 = arg2 | ((int)arg0 | (int)arg1);
    uVar4 = (unsigned)arg2;
    if ((uVar3 & 0xf) == 0) {
        uVar1 = memory_copy_quadwords((__int128 *)(int)arg0,(const __int128 *)(int)arg1,(int)(int)(uVar4 >> 4));
        lVar2 = (int)((int)uVar1 << 4);
    }
    else if ((uVar3 & 7) == 0) {
        uVar1 = memory_copy_doublewords((long long *)(int)arg0,(const long long *)(int)arg1,(int)(int)(uVar4 >> 3));
        lVar2 = (int)((int)uVar1 << 3);
    }
    else if ((uVar3 & 7) == 0) {
        uVar1 = memory_copy_doublewords_alt((long long *)(int)arg0,(const long long *)(int)arg1,(int)(int)(uVar4 >> 3));
        lVar2 = (int)((int)uVar1 << 3);
    }
    else if ((uVar3 & 3) == 0) {
        uVar1 = memory_copy_words((int *)(int)arg0,(const int *)(int)arg1,(int)(int)(uVar4 >> 2));
        lVar2 = (int)((int)uVar1 << 2);
    }
    else if ((uVar3 & 1) == 0) {
        uVar1 = memory_copy_halfwords((short *)(int)arg0,(const short *)(int)arg1,(int)(int)(uVar4 >> 1));
        lVar2 = (int)((int)uVar1 << 1);
    }
    else {
        lVar2 = memory_copy_bytes((char *)(int)arg0,(const char *)(int)arg1,arg2);
    }
    return lVar2;
}

int memory_copy_bytes(char *destination, const char *source, int count)
{
    int copied = 0;
    if (copied < count) {
        if (count > 8) {
            int limit = count - 8;
            do {
                destination[0] = source[0];
                destination[1] = source[1];
                destination[2] = source[2];
                destination[3] = source[3];
                destination[4] = source[4];
                destination[5] = source[5];
                destination[6] = source[6];
                destination[7] = source[7];
                source += 8;
                destination += 8;
                copied += 8;
            } while (copied < limit);
        }
        if (copied < count) {
            do {
                *destination++ = *source++;
                ++copied;
            } while (copied < count);
        }
    }
    return copied;
}

int memory_copy_words(int *destination, const int *source, int count)
{
    int copied = 0;
    if (copied < count) {
        if (count > 8) {
            int limit = count - 8;
            do {
                destination[0] = source[0];
                destination[1] = source[1];
                destination[2] = source[2];
                destination[3] = source[3];
                destination[4] = source[4];
                destination[5] = source[5];
                destination[6] = source[6];
                destination[7] = source[7];
                source += 8;
                destination += 8;
                copied += 8;
            } while (copied < limit);
        }
        if (copied < count) {
            do {
                *destination++ = *source++;
                ++copied;
            } while (copied < count);
        }
    }
    return copied;
}

int memory_copy_doublewords_alt(long long *destination, const long long *source, int count)
{
    int copied = 0;
    if (copied < count) {
        if (count > 8) {
            int limit = count - 8;
            do {
                destination[0] = source[0];
                destination[1] = source[1];
                destination[2] = source[2];
                destination[3] = source[3];
                destination[4] = source[4];
                destination[5] = source[5];
                destination[6] = source[6];
                destination[7] = source[7];
                source += 8;
                destination += 8;
                copied += 8;
            } while (copied < limit);
        }
        if (copied < count) {
            do {
                *destination++ = *source++;
                ++copied;
            } while (copied < count);
        }
    }
    return copied;
}

int memory_copy_quadwords(__int128 *dest, const __int128 *src, int count)
{
    int i;
    for (i = 0; i < count; ++i) *dest++ = *src++;
    return i;
}

int memory_copy_halfwords(short *destination, const short *source, int count)
{
    int copied = 0;
    if (copied < count) {
        if (count > 8) {
            int limit = count - 8;
            do {
                destination[0] = source[0];
                destination[1] = source[1];
                destination[2] = source[2];
                destination[3] = source[3];
                destination[4] = source[4];
                destination[5] = source[5];
                destination[6] = source[6];
                destination[7] = source[7];
                source += 8;
                destination += 8;
                copied += 8;
            } while (copied < limit);
        }
        if (copied < count) {
            do {
                *destination++ = *source++;
                ++copied;
            } while (copied < count);
        }
    }
    return copied;
}

int memory_copy_doublewords(long long *destination, const long long *source, int count)
{
    int copied = 0;
    if (copied < count) {
        if (count > 8) {
            int limit = count - 8;
            do {
                destination[0] = source[0];
                destination[1] = source[1];
                destination[2] = source[2];
                destination[3] = source[3];
                destination[4] = source[4];
                destination[5] = source[5];
                destination[6] = source[6];
                destination[7] = source[7];
                source += 8;
                destination += 8;
                copied += 8;
            } while (copied < limit);
        }
        if (copied < count) {
            do {
                *destination++ = *source++;
                ++copied;
            } while (copied < count);
        }
    }
    return copied;
}
