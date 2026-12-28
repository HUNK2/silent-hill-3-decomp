extern const char D_003bba98[];
extern int sceOpen(const char *, int, ...);
extern int sceRead(int, void *, unsigned);
extern int sceClose(int);
extern int atoi(const char *);

/* The expected record ends in a nine-byte version field. */
int gs_is_new_rom(void)
{
    char record[256];
    int file = sceOpen(D_003bba98, 1);
    unsigned i;
    char *next;
    if (file < 0)
        return -1;

    i = 0;
    next = record;
    for (; i < sizeof record; ++i) {
        sceRead(file, next, 1);
        if (*next++ == 0)
            break;
    }
    sceClose(file);
    return atoi(record + (i - 9)) > 0x01315670;
}



