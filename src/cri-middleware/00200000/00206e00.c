/* The path must be nonempty when supplied; buffer capacity is provisional. */
typedef struct { char bytes[2]; } Prefix;
typedef union {
    Prefix prefix;
    char path[404];
} PathBuffer;

extern PathBuffer D_0037a350;
extern const Prefix D_003c2bd0;
extern char *strcat(char *, const char *);
extern unsigned int strlen(const char *);

void dvci_set_root_dir(const char *path)
{
    char last;
    if (path == 0) {
        D_0037a350.path[0] = 0;
        return;
    }
    if (*path != '/' && *path != '\\')
        D_0037a350.prefix = D_003c2bd0;
    else
        D_0037a350.path[0] = 0;

    strcat(D_0037a350.path, path);
    last = path[strlen(path) - 1];
    if (last == '/' || last == '\\')
        D_0037a350.path[strlen(D_0037a350.path) - 1] = 0;
}
