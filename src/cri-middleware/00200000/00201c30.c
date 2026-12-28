/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern signed char D_01f1e220;
extern unsigned char D_003c1878[];
extern unsigned char D_003c18a0[];
extern void cvfs_report_error(const unsigned char *, ...);
extern int strlen(int);
extern int cvfs_str_to_upper(int);
extern int cvfs_has_device_name(int, int);
extern int memcpy(int, int, int);

void cvFsSetDefDev(int arg0)
{
    int lVar1;
    int lVar2;

    if (arg0 == 0) {
        cvfs_report_error(D_003c1878);
        return;
    }
    lVar1 = strlen(arg0);
    if (lVar1 == 0) {
        D_01f1e220 = 0;
        return;
    }
    cvfs_str_to_upper(arg0);
    lVar2 = cvfs_has_device_name(arg0,lVar1);
    if (lVar2 == 1) {
        memcpy((int)&D_01f1e220,arg0,(int)((int)lVar1 + 1));
        return;
    }
    cvfs_report_error(D_003c18a0);
}
