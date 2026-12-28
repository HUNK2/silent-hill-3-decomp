/* Each constructor argument supplies the maximum and initial counters. */
typedef struct { int count, max, init, waiting, attr, option; } Semaphore;
extern int D_00349c38, D_00349c3c;
extern int CreateSema(Semaphore *);

void libc_init_lock_semaphores(void)
{
    Semaphore first, second;
    first.init = first.max = 1;
    second.init = second.max = 1;
    D_00349c38 = CreateSema(&first);
    D_00349c3c = CreateSema(&second);
}
