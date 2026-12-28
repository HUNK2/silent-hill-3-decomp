/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_0036b8f8[];
extern int adxb_exec_handle(void *);

void adxb_exec_server(void)
{
    short *psVar1;
    int iVar2;

    psVar1 = D_0036b8f8;
    iVar2 = 0xf;
    do {
        if (*psVar1 == 1) {
            adxb_exec_handle(psVar1);
        }
        iVar2 = iVar2 + -1;
        psVar1 = psVar1 + 100;
    } while (-1 < iVar2);
}
