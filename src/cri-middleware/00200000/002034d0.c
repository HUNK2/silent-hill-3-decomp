/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern unsigned char D_01f1e230[];
extern unsigned char D_003c2400[];
extern int cvfs_get_default_device(void);
extern int cvfs_has_volume_support(int);
extern int strcpy(int, int);
extern int sprintf(int, int, ...);

void cvfs_add_device_prefix(int arg0,int arg1)
{
    int iVar1;

    if (arg0 == 0) {
        arg0 = cvfs_get_default_device();
    }
    iVar1 = cvfs_has_volume_support(arg0);
    if (iVar1 == 1) {
        strcpy((int)D_01f1e230,arg1);
        sprintf(arg1,(int)D_003c2400,arg0,(int)D_01f1e230);
        return;
    }
}
