/* A handle is an index into the 32-entry file table. */
typedef struct { int handle, flags, extra[2]; } File;
extern File D_003cc900[32];
extern int D_003495b0;
extern void fileio_init_semaphores(void);
extern int WaitSema(int), SignalSema(int);

File *fileio_get_descriptor(unsigned index)
{
    File *entry;
    fileio_init_semaphores();
    WaitSema(D_003495b0);
    if (index >= 32) {
        SignalSema(D_003495b0);
        return 0;
    }
    entry = &D_003cc900[index];
    SignalSema(D_003495b0);
    return entry;
}
