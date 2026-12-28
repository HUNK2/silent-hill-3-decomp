/* Compare a short path prefix against the device prefix. */
extern void *memset(void *, int, unsigned int);
extern int strcmp(const char *, const char *);
extern const char D_003c3098[];

int htci_is_host_path(const char *path)
{
    char prefix[6];
    memset(prefix, 0, sizeof(prefix));
    __builtin_memcpy(prefix, path, 4);
    prefix[5] = 0;
    return strcmp(prefix, D_003c3098) == 0;
}

