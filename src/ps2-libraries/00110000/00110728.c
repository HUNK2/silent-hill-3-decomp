/* Acquire the recursive semaphore for the current thread. */
extern volatile int D_0034cde0;
extern int D_0034cde4;
extern int D_00349c38;
extern int GetThreadId(void);
extern int WaitSema(int);

void __malloc_lock(void)
{
    int owner = GetThreadId();
    if (D_0034cde0 == owner) {
        D_0034cde4 = *(volatile int *)&D_0034cde4 + 1;
        return;
    }
    WaitSema(D_00349c38);
    D_0034cde0 = owner;
    D_0034cde4 = *(volatile int *)&D_0034cde4 + 1;
}

