/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_0037cf68[];
extern int mfci_exec_handle(void *);

void mfci_exec_server(void)
{
    signed char *pcVar1;
    int iVar2;

    pcVar1 = D_0037cf68;
    iVar2 = 0x27;
    do {
        if (*pcVar1 != '\0') {
            mfci_exec_handle(pcVar1);
        }
        iVar2 = iVar2 + -1;
        pcVar1 = pcVar1 + 0x38;
    } while (-1 < iVar2);
}
