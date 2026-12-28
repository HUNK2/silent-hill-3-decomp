
extern unsigned char D_003494f4[];
extern unsigned char D_003ccb28[];
extern unsigned char *D_003495b8;
extern int memcmp(const void *, const void *, unsigned int);

int fileio_is_version_mismatch(void)
{
    const void *expected = D_003494f4;
    const void *actual = D_003ccb28;
    int result = 0;
    if (memcmp(actual, expected, 4) &&
        memcmp(actual, D_003495b8, 4)) {
        result = memcmp(expected, D_003495b8, 4) != 0;
    }
    return result;
}

