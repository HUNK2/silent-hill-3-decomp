/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int D_0034ac24;
extern int D_0034ac3c;
extern void scecd_on_power_off(void);
extern int DIntr(void);
extern void sceSifAddCmdHandler(int, void (*)(void), void *);
extern int EIntr(void);

int scecd_add_power_off_handler(void)
{
    int lVar1;

    D_0034ac24 = 1;
    lVar1 = DIntr();
    sceSifAddCmdHandler(-2147483630,scecd_on_power_off,0);
    if (lVar1 != 0) {
        EIntr();
    }
    D_0034ac24 = 0;
    D_0034ac3c = 1;
    return 1;
}
