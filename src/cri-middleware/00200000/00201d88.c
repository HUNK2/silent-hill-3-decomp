/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int cvfs_copy_default_device(int);
extern int cvfs_add_device_prefix(int, int);
extern int cvfs_find_device(int);
extern int strcpy(int, int);

int cvfs_resolve_device(int arg0,int arg1,int arg2)
{
    int iVar1;

    if ((*(signed char *)arg0 == '\0') && (cvfs_copy_default_device(arg0), *(signed char *)arg0 == '\0')) {
        return 0;
    }
    cvfs_add_device_prefix(arg0,arg1);
    iVar1 = cvfs_find_device(arg0);
    if (iVar1 == 0) {
        cvfs_copy_default_device(arg0);
        iVar1 = cvfs_find_device(arg0);
        if (iVar1 != 0) strcpy(arg1,arg2);
        else return 0;
    }
    return iVar1;
}
