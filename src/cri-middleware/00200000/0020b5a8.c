/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int dtr_destroy(int);
extern int dtx_call_server(int, int, int, int, int);
extern int ps2rna_free_psj(int);

void ps2rna_destroy(int arg0)
{
    int iVar1;
    int iVar2;
    int *piVar3;
    int iVar4;
    int auStack_30 [4];

    iVar2 = *(int *)((unsigned char *)arg0 + 4);
    iVar4 = 0;
    if (0 < iVar2) {
        piVar3 = (int *)((unsigned char *)arg0 + 0x10);
        iVar1 = *piVar3;
        while( 1 ) {
            piVar3 = piVar3 + 1;
            if ((int)iVar1 != 0) {
                dtr_destroy((int)iVar1);
                iVar2 = *(int *)((unsigned char *)arg0 + 4);
            }
            iVar4 = iVar4 + 1;
            if (iVar2 <= iVar4) break;
            iVar1 = *piVar3;
        }
    }
    auStack_30[0] = *(int *)((unsigned char *)arg0 + 0x20);
    dtx_call_server(9,(int)(int)auStack_30,1,0,0);
    iVar2 = *(int *)((unsigned char *)arg0 + 4);
    iVar4 = 0;
    if (0 < iVar2) {
        piVar3 = (int *)((unsigned char *)arg0 + 8);
        iVar1 = *piVar3;
        while( 1 ) {
            piVar3 = piVar3 + 1;
            if ((int)iVar1 != 0) {
                ps2rna_free_psj((int)iVar1);
                iVar2 = *(int *)((unsigned char *)arg0 + 4);
            }
            iVar4 = iVar4 + 1;
            if (iVar2 <= iVar4) break;
            iVar1 = *piVar3;
        }
    }
    *(unsigned char *)arg0 = 0;
}
