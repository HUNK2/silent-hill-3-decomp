extern void softfloat_unpack_double(const long long *, void *);
extern int __fpcmp_parts_d(void *, void *);

int softfloat_compare_double(long long left, long long right)
{
    unsigned char unpackedLeft[32];
    unsigned char unpackedRight[32];
    long long leftBits;
    long long rightBits;

    leftBits = left;
    rightBits = right;
    softfloat_unpack_double(&leftBits, unpackedLeft);
    softfloat_unpack_double(&rightBits, unpackedRight);
    return __fpcmp_parts_d(unpackedLeft, unpackedRight);
}
