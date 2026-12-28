/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int adxstm_tell(int);

int adxstm_start(int arg0)
{
    int iVar1;

    if (*(int *)(arg0 + 0x14) == 0) {
        *(int *)(arg0 + 0x34) = 0;
        *(int *)(arg0 + 0xc) = 0;
        *(unsigned char *)(arg0 + 1) = 3;
    }
    else {
        *(int *)(arg0 + 0x34) = 0;
        *(unsigned char *)(arg0 + 1) = 2;
        iVar1 = adxstm_tell(arg0);
        *(unsigned char *)(arg0 + 3) = 0;
        *(int *)(arg0 + 0xc) = iVar1;
    }
    return 1;
}
