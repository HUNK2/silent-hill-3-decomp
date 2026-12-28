/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_00378670[];
extern int DTR_ExecHndl(void *);
extern int dtx_exec_server(void);

void dtr_exec_server(void)
{
    signed char *pcVar1;
    int iVar2;

    pcVar1 = D_00378670;
    iVar2 = 0x1f;
    do {
        if (*pcVar1 == '\x01') {
            DTR_ExecHndl(pcVar1);
        }
        iVar2 = iVar2 + -1;
        pcVar1 = pcVar1 + 0x40;
    } while (-1 < iVar2);
    dtx_exec_server();
}
