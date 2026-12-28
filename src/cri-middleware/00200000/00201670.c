/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_00378228[];
extern int adxdec_exec_handle(void *);

void adxdec_exec_server(void)
{
    int *piVar1;
    int iVar2;

    piVar1 = D_00378228;
    iVar2 = 0xf;
    do {
        if (*piVar1 == 1) {
            adxdec_exec_handle(piVar1);
        }
        iVar2 = iVar2 + -1;
        piVar1 = piVar1 + 0xf;
    } while (-1 < iVar2);
}
