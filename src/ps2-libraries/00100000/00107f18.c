
extern unsigned char D_003494f4[];
extern unsigned char D_003ccfa8[];
extern unsigned char *D_003495cc;
extern int memcmp(const void *, const void *, unsigned int);

int loadfile_is_version_mismatch(void)
{
    const void *expected = D_003494f4;
    const void *actual = D_003ccfa8;
    int result = 0;
    if (memcmp(actual, expected, 4) &&
        memcmp(actual, D_003495cc, 4)) {
        result = memcmp(expected, D_003495cc, 4) != 0;
    }
    return result;
}

