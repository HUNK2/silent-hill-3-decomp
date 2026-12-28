/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern unsigned char D_003c1178[];
extern int cri_error_report(int);
extern int adxrna_set_volume(int, int);

void ADXT_SetOutVol(int arg0,int arg1)
{
    if (arg0 == 0) {
        cri_error_report((int)D_003c1178);
        return;
    }
    *(short *)(arg0 + 0x40) = (short)arg1;
    adxrna_set_volume(*(int *)(arg0 + 0xc),arg1);
}
