/* Completion callback. The current state is visible to other SDK routines. */
extern volatile int D_0034ac54, D_0034ac58;
extern volatile int D_0034ac30;
extern volatile int D_0034ac28, D_0034ac20;
extern int D_0034ac14, D_003ce440;
extern int iSignalSema(int);

void scecd_on_command_end(const int *reply)
{
    D_0034ac54 = *reply;
    D_0034ac58 = D_0034ac54;
    if (D_0034ac54 == 11) {
        D_0034ac54 = 0;
        D_0034ac30 = 0;
        return;
    }
    iSignalSema(D_0034ac28);
    if (*(volatile int *)&D_0034ac14 != 0 && *(volatile int *)&D_003ce440 != 0)
        iSignalSema(D_0034ac20);
    else
        D_0034ac30 = 0;
    D_0034ac54 = 0;
}


