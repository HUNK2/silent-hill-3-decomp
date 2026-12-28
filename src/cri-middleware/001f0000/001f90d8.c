/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int adxf_log_command(int, int, int, int, int);
extern int ADXF_Stop(int);
extern int adxstm_close(int);
extern int memset(int, int, int);

void adxf_close(int arg0)
{
    int iVar1;

    adxf_log_command(3,0,arg0,-1,-1);
    if (arg0 == 0) {
        return;
    }
    if (*(signed char *)(arg0 + 1) == '\x02') {
        ADXF_Stop(arg0);
        iVar1 = *(int *)(arg0 + 4);
    }
    else {
        iVar1 = *(int *)(arg0 + 4);
    }
    if (iVar1 != 0) {
        adxstm_close(iVar1);
    }
    memset(arg0,0,0x38);
    adxf_log_command(3,1,arg0,-1,-1);
}
