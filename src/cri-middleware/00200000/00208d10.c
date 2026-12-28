/* A relative path gets the default slash prefix. Buffer extent is provisional. */
typedef struct {
    char bytes[2];
} Prefix;

extern Prefix D_0037a908;
extern const Prefix D_003c30a0;
extern char *strcpy(char *, const char *);

void htci_set_root_dir(const char *path)
{
    if (path == 0) {
        D_0037a908.bytes[0] = 0;
        return;
    }
    if (*path != '/' && *path != '\\')
        D_0037a908 = D_003c30a0;
    else
        D_0037a908.bytes[0] = 0;
    strcpy(D_0037a908.bytes, path);
}
