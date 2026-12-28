/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int srd_wait_and_lock(void);
extern int srd_set_trace_code(int);
extern int sceIoctl(int, int, void *);
extern int srd_unlock(void);

int htci_is_handle_ready(int arg0)
{
    int bVar1;
    int lVar2;

    srd_wait_and_lock();
    srd_set_trace_code(0x960);
    lVar2 = sceIoctl(*(int *)(arg0 + 0x18),1,(int *)(arg0 + 0x14));
    srd_set_trace_code(0x961);
    srd_unlock();
    bVar1 = 0;
    if (-1 < lVar2) {
        bVar1 = *(int *)(arg0 + 0x14) != 1;
    }
    return bVar1;
}
