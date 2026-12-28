/* unknown/string_utils: 0x00130c50 to 0x00130f80. The grouping is well supported. */

#include "game/unknown/string_utils.h"

typedef int (*Callback)(const char *);

int string_compare(const volatile unsigned char *a, const volatile unsigned char *b)
{
    int difference;
    unsigned right;
    unsigned address;
again:
    address = (unsigned)a;
    right = *b;
    a = (const volatile unsigned char *)(address + 1);
    difference = *(const volatile unsigned char *)address - right;
    if (difference)
        goto done;
    if (++b, right)
        goto again;
done:
    return difference;
}

int string_compare_until(const unsigned char *first, const unsigned char *second,
                 int (*test)(const unsigned char *))
{
    int (*stop)(const unsigned char *) = test;
    const unsigned char *s1 = first;
    const unsigned char *s2 = second;
    unsigned char right, left;
    unsigned left_value, right_value;
    int difference;
    do {
        if (stop(s2) != 0)
            right = 0;
        else
            right = *s2++;
        if (stop(s1) != 0)
            left = 0;
        else
            left = *s1++;
        left_value = left;
        right_value = right;
        difference = left_value - right_value;
        if (difference != 0)
            break;
    } while ((unsigned char)left_value != 0);
    return difference;
}

int string_copy_get_length(char *d,const char *s) { int n=0; while ((*d++=*s++)!=0) n++; return n; }

int string_copy_limited(char *dst,const char *src,int n) { int i=0; while (i<n && (*dst++=*src++)) i++; return i; }

int string_copy_until(char *dst, const char *src, int (*stop)(const char *), int max)
{
    int i = 0;
    int keep;
    goto check;
    do {
        ++i;
    check:
        if (i >= max)
            break;
        *dst = *src;
        keep = !stop(dst++);
        if (keep)
            keep = !stop(src++);
    } while (keep);
    return i;
}

int string_find_char(const char *s,char c) { int i=0,r=-1; char v; goto test; loop: ++i; test: v=*s; if(v==c) { r=i; goto done; } ++s; if(v) goto loop; done: return r; }

int string_length(char *p) { int n=0; while (*p++) n++; return n; }

int string_count_until(const char *text, Callback callback)
{
    int count = 0;
    while (!callback(text++)) {
        ++count;
    }
    return count;
}

int string_common_prefix(char *a,char *b) { int n=0; while (*a==*b && *a) { a++; b++; n++; } return n; }

int string_common_prefix_until(const char *s3, const char *s2, int (*s1)(const char *)) {
    int s0 = 0;
    while (*s3 == *s2 && !s1(s2++) && !s1(s3++)) {
        s0++;
    }
    return s0;
}
