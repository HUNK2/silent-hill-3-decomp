/* The semaphore constructor consumes the explicitly initialized fields. */
typedef struct { int count, max, init, waiting, attr, option; } Semaphore;
extern int D_003495ac;
extern int CreateSema(Semaphore *);

void fileio_init_lock(void)
{
    Semaphore info;
    if (D_003495ac != -1)
        return;
    info.init = 1;
    info.max = 1;
    info.option = 0;
    D_003495ac = CreateSema(&info);
}
