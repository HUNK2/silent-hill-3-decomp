/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern unsigned char D_0036cf50[];
extern int D_0036cf54;
extern int ADXF_GetStat(void *);
extern int ADXF_Stop(void *);
extern int adxf_end_partition_load(void);

void adxf_cancel_partition_load(void)
{
    int iVar1;

    if (((*(int *)(D_0036cf50)) != 0) && (-1 < D_0036cf54)) {
        iVar1 = ADXF_GetStat((*(int *)(D_0036cf50)));
        if (iVar1 != 1) {
            ADXF_Stop((*(int *)(D_0036cf50)));
        }
        adxf_end_partition_load();
        return;
    }
}
