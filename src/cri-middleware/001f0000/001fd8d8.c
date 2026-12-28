/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int cvFsGetFileSize(int);

int adxstm_get_fname_sectors(int arg0,int arg1)
{
    int iVar1;
    int iVar2;

    iVar1 = cvFsGetFileSize(arg0);
    iVar2 = iVar1;
    if (iVar1 < 0) {
        iVar2 = iVar1 + 0x7ff;
    }
    iVar2 = iVar2 >> 0xb;
    *(int *)arg1 = iVar2;
    if (0 < iVar1 + iVar2 * -0x800) {
        *(int *)arg1 = iVar2 + 1;
    }
    return 1;
}
