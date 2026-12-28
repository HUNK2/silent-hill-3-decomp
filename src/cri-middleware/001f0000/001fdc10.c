/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern void D_001fdbf8(void *, void *);
extern unsigned char D_003c0e98[];
extern void *htci_get_interface(void);
extern void cvfs_set_error_callback(void (*)(void *, void *), void *);
extern void cvFsAddDev(const unsigned char *, void *(*)(void), int);
extern void cvFsSetDefDev(const unsigned char *);
extern int htci_set_open_mode(void *);
extern int htci_set_root_dir(int);

void adx_setup_host_fs(int arg0)
{
    cvfs_set_error_callback(D_001fdbf8,0);
    cvFsAddDev(D_003c0e98,htci_get_interface,0);
    cvFsSetDefDev(D_003c0e98);
    if (arg0 != 0) {
        htci_set_open_mode(((int *)arg0)[1]);
        htci_set_root_dir(*(int *)arg0);
        return;
    }
    htci_set_open_mode(0);
    htci_set_root_dir(0);
}
