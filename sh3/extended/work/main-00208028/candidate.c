/* Compare a short path prefix against the device prefix. */
extern void *FUN_00110668(void *, int, unsigned int);
extern int FUN_00112c30(const char *, const char *);
extern const char D_003c3098[];

int FUN_00208028(const char *path)
{
    char prefix[6];
    FUN_00110668(prefix, 0, sizeof(prefix));
    __builtin_memcpy(prefix, path, 4);
    prefix[5] = 0;
    return FUN_00112c30(prefix, D_003c3098) == 0;
}

