/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern void adx_on_dvd_fs_error(void *, void *);
extern unsigned char D_003c0e90[];
extern void *dvci_get_interface(void);
extern void cvfs_set_error_callback(void (*)(void *, void *), void *);
extern void cvFsAddDev(const unsigned char *, void *(*)(void), int);
extern void cvFsSetDefDev(const unsigned char *);
extern int dvci_set_read_mode(int, int, int, int);
extern int dvci_set_root_dir(int);

void adx_setup_dvd_fs(int arg0)
{
    int *puVar1;

    cvfs_set_error_callback(adx_on_dvd_fs_error,0);
    cvFsAddDev(D_003c0e90,dvci_get_interface,0);
    cvFsSetDefDev(D_003c0e90);
    if (arg0 != 0) {
        puVar1 = (int *)arg0;
        dvci_set_read_mode(puVar1[2],puVar1[3],puVar1[4],puVar1[1]);
        dvci_set_root_dir(*puVar1);
        return;
    }
    dvci_set_read_mode(0,0,0,0);
    dvci_set_root_dir(0);
}
