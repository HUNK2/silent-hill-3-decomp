/* Destination, when supplied, holds up to 1023 bytes plus the terminator. */
extern char D_003cecc0[];
extern unsigned strlen(const char *);
extern void *memcpy(void *, const void *, unsigned);

void mc_chdir_end(char *destination)
{
    const char *source;
    unsigned length;
    if (destination != 0) {
        source = (const char *)((unsigned)D_003cecc0 | 0x20000000u);
        if (strlen(source) < 1024)
            length = strlen(source);
        else
            length = 1023;
        memcpy(destination,
                     (const char *)((unsigned)D_003cecc0 | 0x20000000u), length);
        destination[length] = 0;
    }
}
