/* Both semaphores are initialized with the same constructor argument. */
typedef struct { int count, max, init, waiting, attr, option; } Semaphore;
extern int D_003495b0, D_003495b4;
extern int CreateSema(Semaphore *);

void fileio_init_semaphores(void)
{
    Semaphore info;
    if (D_003495b0 != -1)
        return;
    info.init = 1;
    info.max = 1;
    info.option = 0;
    D_003495b0 = CreateSema(&info);
    D_003495b4 = CreateSema(&info);
}
