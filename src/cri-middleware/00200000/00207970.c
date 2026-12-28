/* Local descriptor field meanings are provisional. */
typedef struct {
    signed char active, shared;
    unsigned char operation;
    unsigned char reserved[21];
    int fd;
} Descriptor;

extern int D_0037a904;
extern const char D_003c2fe8[];
extern void htCiStopTr(Descriptor *), htci_clear_handle(Descriptor *);
extern void htci_wait_disc_read(void), srd_wait_and_lock(void), srd_unlock(void);
extern void srd_set_trace_code(int), debug_printf(const char *, ...);
extern int sceClose(int);

void htci_close(Descriptor *descriptor)
{
    int result;
    if (descriptor == 0)
        return;
    if (descriptor->operation >= 2)
        htCiStopTr(descriptor);
    if (descriptor->shared == 0) {
        htci_wait_disc_read();
        srd_wait_and_lock();
        srd_set_trace_code(0xd48);
        result = sceClose(descriptor->fd);
        srd_set_trace_code(0xd49);
        srd_unlock();
        if (result < 0 && D_0037a904 != 2)
            debug_printf(D_003c2fe8);
    }
    descriptor->active = 0;
    htci_clear_handle(descriptor);
}
