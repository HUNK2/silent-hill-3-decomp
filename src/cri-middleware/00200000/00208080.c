/* Path helpers ahead of the path builder, in original order. */
extern unsigned strlen(const char *);

/* SH3_CONTEXT 0x00207fb8 */
int htci_has_device_name(const char *p)
{
    unsigned length = strlen(p);
    unsigned i = 0;

    if (length > 16) length = 16;
    if (length) {
        do {
            char c = p[i];
            ++i;
            if (c == ':') return 1;
        } while (i < length);
    }
    return 0;
}
extern void *memset(void *, int, unsigned int);
extern int strcmp(const char *, const char *);
extern const char D_003c3098[];

/* SH3_CONTEXT 0x00208028 */
int htci_is_host_path(const char *path)
{
    char prefix[6];
    memset(prefix, 0, sizeof(prefix));
    __builtin_memcpy(prefix, path, 4);
    prefix[5] = 0;
    return strcmp(prefix, D_003c3098) == 0;
}

/* Build a device path and normalize its path separators. */
extern const char D_0037a908[], D_0037aa10[], D_003c30a0[];
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);

void htci_make_full_path(const char *path, char *output)
{
    int size, i;
    output[0] = 0;
    if (!htci_has_device_name(path))
        strcpy(output, D_0037aa10);
    if (htci_is_host_path(output) == 1) {
        const char *prefix = D_0037a908;
        char end;
        strcat(output, prefix);
        end = prefix[strlen(prefix) - 1];
        if (end != '\\' && end != '/' && end != 0 &&
            path[0] != '\\' && path[0] != '/')
            strcat(output, D_003c30a0);
    }
    strcat(output, path);
    size = strlen(output);
    for (i = 0; i < size; ++i) {
        if (output[i] == '\\')
            output[i] = '/';
    }
}
