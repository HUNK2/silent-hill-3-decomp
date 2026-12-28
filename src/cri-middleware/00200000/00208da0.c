/* The six-byte default includes its terminating NUL. */
typedef struct {
    char bytes[6];
} DefaultPrefix;

extern DefaultPrefix D_0037aa10;
extern const DefaultPrefix D_003c31f0;
extern char *strcpy(char *, const char *);

void htci_set_device_name(const char *prefix)
{
    if (prefix == 0)
        D_0037aa10 = D_003c31f0;
    else
        strcpy(D_0037aa10.bytes, prefix);
}
