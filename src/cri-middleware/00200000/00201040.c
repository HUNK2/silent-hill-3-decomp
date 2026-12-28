/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int adxstm_get_status(int);
extern int lsc_get_stat(int);

void adxt_check_read_error(int arg0)
{
    int iVar1;

    if (*(int *)(arg0 + 8) != 0) {
        iVar1 = adxstm_get_status(*(int *)(arg0 + 8));
        if (iVar1 != 4) {
            iVar1 = *(int *)(arg0 + 0x94);
            goto block_00201084;
        }
        *(unsigned short *)(arg0 + 0x60) = 0xffff;
        *(unsigned char *)(arg0 + 1) = 6;
    }
    iVar1 = *(int *)(arg0 + 0x94);
block_00201084:
    if ((iVar1 != 0) && (iVar1 = lsc_get_stat(iVar1), iVar1 == 3)) {
        *(unsigned short *)(arg0 + 0x60) = 0xffff;
        *(unsigned char *)(arg0 + 1) = 6;
    }
}
