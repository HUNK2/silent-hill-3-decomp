/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern unsigned char D_003c0230[];
extern int cri_error_report(int);
extern int ADXF_ReadNw32(int, int, int);

int ADXF_ReadNw(int arg0,int arg1,int arg2)
{
    int iVar1;

    if ((arg2 & 0x3fU) != 0) {
        cri_error_report((int)D_003c0230);
        return -3;
    }
    iVar1 = ADXF_ReadNw32(arg0,arg1,arg2);
    return iVar1;
}
