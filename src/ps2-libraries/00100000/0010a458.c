/* Wait for CD-ROM callback work, or clear the callback state on shutdown. */
typedef void (*Callback)(int);
extern int D_0034ac20, D_0034ac54, D_0034ac14, D_003ce44c;
extern volatile int D_0034ac30;
extern int D_0034ac10;
extern volatile int D_0034ac58;
extern Callback D_003ce440;
extern const char D_003bb260[];
extern int WaitSema(int);
extern void ExitDeleteThread(void), kernel_tty_printf(const char *, ...);

void scecd_callback_thread(void)
{
    for (;;) {
        WaitSema(D_0034ac20);
        if (D_0034ac54 == -1) {
            D_0034ac30 = 0;
            D_0034ac54 = 0;
            D_0034ac14 = 0;
            D_003ce44c = 0;
            ExitDeleteThread();
        }
        if (D_0034ac10 > 0)
            kernel_tty_printf(D_003bb260, (int)D_003ce440, D_0034ac58);
        if (D_003ce440 && D_0034ac58)
            D_003ce440(D_0034ac58);
        D_0034ac30 = 0;
    }
}
