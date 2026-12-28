/* Wait for N-command completion, or return its pending status immediately. */
extern int D_0034ac10, D_0034ac30;
extern unsigned char D_0034bdd0[];
extern const char D_003bb338[];
extern void kernel_tty_printf(const char *, ...), scecd_delay(unsigned short);
extern int sceSifCheckStatRpc(void *);

int sceCdSync(int poll)
{
    if (poll == 0) {
        if (D_0034ac10 > 0)
            kernel_tty_printf(D_003bb338);
        while (D_0034ac30 != 0 || sceSifCheckStatRpc(D_0034bdd0) != 0)
            scecd_delay(60);
        return 0;
    }
    if (D_0034ac30 != 0 || sceSifCheckStatRpc(D_0034bdd0) != 0)
        return 1;
    return 0;
}

