/* Submit the SDK request and copy its eight-byte output through the uncached view. */
extern int D_0034be00[], D_0034ac2c, D_0034ac10;
extern unsigned char D_0034c648[];
extern const char D_003bb438[], D_003bb458[];
extern int scecd_begin_scmd(int);
extern int kernel_tty_printf(const char *, ...);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);
extern int SignalSema(int);

int sceCdReadClock(void *out)
{
    int result;
    if (!scecd_begin_scmd(0xf))
        return 0;
    if (D_0034ac10 > 0)
        kernel_tty_printf(D_003bb438);
    if (sceSifCallRpc(D_0034c648, 1, 0, 0, 0, D_0034be00, 16, 0, 0) < 0) {
        SignalSema(D_0034ac2c);
        return 0;
    }
    __builtin_memcpy(out, (void *)((unsigned)(D_0034be00 + 1) | 0x20000000u), 8);
    if (D_0034ac10 > 0)
        kernel_tty_printf(D_003bb458);
    result = *(int *)((unsigned)D_0034be00 | 0x20000000u);
    SignalSema(D_0034ac2c);
    return result;
}
