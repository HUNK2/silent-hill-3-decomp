/* Wait until the RPC client has no outstanding command, or poll once. */
extern int D_0034ac10;
extern unsigned char D_0034c648[];
extern const char D_003bb348[];
extern void kernel_tty_printf(const char *, ...), scecd_delay(unsigned short);
extern int sceSifCheckStatRpc(void *);

int sceCdSyncS(int poll)
{
    if (poll == 0) {
        if (D_0034ac10 > 0)
            kernel_tty_printf(D_003bb348);
        while (sceSifCheckStatRpc(D_0034c648) != 0)
            scecd_delay(60);
        return 0;
    }
    return sceSifCheckStatRpc(D_0034c648);
}

