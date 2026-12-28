/* A zero flags word marks an unused slot. Reserve it under the semaphore. */
typedef struct { int handle, flags, extra[2]; } File;
extern File D_003cc900[32];
extern int D_003495b0;
extern void fileio_init_semaphores(void);
extern int WaitSema(int), SignalSema(int);

File *fileio_alloc_descriptor(void)
{
    File *entry;
    fileio_init_semaphores();
    WaitSema(D_003495b0);
    for (entry = D_003cc900; entry < D_003cc900 + 32; ++entry) {
        if (entry->flags == 0) {
            entry->flags = 0x10000000;
            SignalSema(D_003495b0);
            return entry;
        }
    }
    SignalSema(D_003495b0);
    return 0;
}
