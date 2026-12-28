/* Create the three semaphores together when either primary handle is absent. */
typedef struct { int count, max, init, waiting, attr, option; } Semaphore;
extern volatile int D_0034ac28, D_0034ac2c;
extern volatile int D_0034ac20;
extern volatile int D_0034ac30;
extern int CreateSema();

void scecd_init_semaphores(void)
{
    Semaphore info;
    if (D_0034ac28 != -1 && D_0034ac2c != -1)
        return;
    info.max = info.init = 1;
    info.option = 0;
    D_0034ac28 = CreateSema(&info);
    D_0034ac2c = CreateSema(&info);
    info.init = 0;
    D_0034ac20 = CreateSema(&info);
    D_0034ac30 = 0;
}
