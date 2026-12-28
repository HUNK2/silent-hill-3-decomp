/* Swap the two registered handler words while the dispatch system is locked.
 * The registration argument and handler word types are provisional. */
typedef struct {
    unsigned int handler;
    unsigned int context;
} Registration;
extern Registration D_003ccb80;
extern int D_003495a4;
extern int fileio_lock(int);
extern void sceFsInit(void);
extern int DIntr(void);
extern void EIntr(void);
extern void fileio_unlock(void);

unsigned int fileio_set_event_callback(unsigned int handler, unsigned int context)
{
    register volatile Registration *entry = &D_003ccb80;
    unsigned int previous;
    int interruptState;
    fileio_lock(0x1b);
    if (!D_003495a4)
        sceFsInit();
    interruptState = DIntr();
    previous = D_003ccb80.handler;
    entry->context = context;
    D_003ccb80.handler = handler;
    if (interruptState)
        EIntr();
    fileio_unlock();
    return previous;
}


