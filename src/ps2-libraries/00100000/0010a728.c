extern int D_0034ac14;
extern int D_0034ac20;
extern int D_0034ac28;
extern int D_0034ac2c;
extern int D_0034ac54;
extern void SignalSema(int);
extern int DeleteSema(int);
extern int DIntr(void);
extern int EIntr(void);
extern int sceSifRemoveCmdHandler(int);



void scecd_exit_library(void)
{
    int interrupts;
    if (D_0034ac14 != 0) {

 D_0034ac54 = -1; do { SignalSema(D_0034ac20); } while (0);
    }
    DeleteSema(D_0034ac28);
    DeleteSema(D_0034ac2c);
    DeleteSema(D_0034ac20);
    interrupts = DIntr();
    sceSifRemoveCmdHandler(-2147483630);
    if (interrupts != 0)
        EIntr();
}
