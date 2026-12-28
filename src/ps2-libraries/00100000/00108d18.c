extern const char D_003bb180[], D_003bb190[];
extern int kernel_tty_printf(const char *, ...);
extern void sceSifInitRpc(int), sceSifExitRpc(void);
extern int sceSifResetIop(const char *, unsigned);


/* Build the prefixed command within the packet's 80-byte path field.
   Eleven bytes are reserved for the prefix and terminator. */
int sceSifRebootIop(const char *path)
{
    char command[80];
    const char *prefix = D_003bb180;
    char *out;
    const char *end, *base;

    for (end = path; *end; end++)
        ;
    base = path - 11;
    if ((unsigned)(end - base) > 80) {
        kernel_tty_printf(D_003bb190, path);
        return 0;
    }
    sceSifInitRpc(0);
    sceSifExitRpc();
    out = command;
    while (*prefix)
        *out++ = *prefix++;
    while (*path)
        *out++ = *path++;
    *out = '\0';
    return sceSifResetIop(command, 0);
}
