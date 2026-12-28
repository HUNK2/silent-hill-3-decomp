/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int htci_wait_by_fd(int);
extern int srd_wait_and_lock(void);
extern int srd_set_trace_code(int);
extern int sceLseek(int, int, int);
extern int srd_unlock(void);

int htci_get_size_by_fd(int arg0)
{
    int iVar1;
    int iVar2;

    htci_wait_by_fd(arg0);
    srd_wait_and_lock();
    srd_set_trace_code(0xc1c);
    iVar1 = sceLseek(arg0,0,0);
    srd_set_trace_code(0xc1d);
    srd_unlock();
    iVar2 = 0;
    if (-1 < iVar1) {
        htci_wait_by_fd(arg0);
        srd_wait_and_lock();
        srd_set_trace_code(0xc80);
        iVar1 = sceLseek(arg0,0,2);
        srd_set_trace_code(0xc81);
        srd_unlock();
        if (iVar1 < 0) iVar2 = 0;
        else iVar2 = iVar1;
    }
    return iVar2;
}
