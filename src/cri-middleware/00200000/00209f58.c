/* The 17-byte name contains a hexadecimal address and size separated by a dot. */
extern char D_0037d828[];
extern const char D_003c3448[], D_003c3488[];
extern unsigned int strlen(const char *);
extern int sprintf(char *, const char *, ...);
extern void mfci_call_error_callback(void *, const char *);
extern long long strtoul(const char *, const char **, int);

int mfci_get_adr_size(const char *name, int *size)
{
    const char *tail;
    int address;
    if (strlen(name) != 17) {
        sprintf(D_0037d828, D_003c3448, name);
        mfci_call_error_callback(0, D_0037d828);
    }
    if (name[8] != '.') {
        sprintf(D_0037d828, D_003c3488, name);
        mfci_call_error_callback(0, D_0037d828);
    }
    tail = name;
    address = (int)strtoul(name, &tail, 16);
    if (*tail != 0)
        ++tail;
    if (size != 0)
        *size = (int)strtoul(tail, &tail, 16);
    return address;
}
