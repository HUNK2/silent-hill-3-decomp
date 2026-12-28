typedef struct {
    int descriptor;
    volatile int open; /* Shared with callbacks: cleared when opening fails. */
    int reserved[2];
} Handle;

extern Handle D_003cc900[];
extern int D_003495a4, D_003495b0;
extern Handle *fileio_alloc_descriptor(void);
extern int fileio_lock(int);
extern void fileio_unlock(void), sceFsInit(void);
extern int fileio_send_path_command(const char *, int);
extern int WaitSema(int), SignalSema(int);

int fileio_open_directory(const char *path)
{
    Handle *handle;
    int descriptor;
    fileio_lock(9);
    if (!D_003495a4)
        sceFsInit();
    fileio_unlock();
    handle = fileio_alloc_descriptor();
    if (!handle)
        return -19;
    descriptor = fileio_send_path_command(path, 9);
    if (descriptor < 0) {
        WaitSema(D_003495b0);
        handle->open = 0;
        SignalSema(D_003495b0);
        return descriptor;
    }
    WaitSema(D_003495b0);
    handle->descriptor = descriptor;
    descriptor = handle - D_003cc900;
    SignalSema(D_003495b0);
    return descriptor;
}
