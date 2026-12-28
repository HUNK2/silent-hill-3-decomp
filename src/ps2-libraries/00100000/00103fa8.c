/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int DIntr(void);
extern int EIntr(void);

int sceSifGetNextRequest(int arg0)
{
    int iVar1;
    int uVar2;

    DIntr();
    iVar1 = *(int *)(arg0 + 0xc);
    if (iVar1 == 0) {
        *(int *)(arg0 + 4) = 0;
    }
    else {
        uVar2 = *(int *)(iVar1 + 0x3c);
        *(int *)(arg0 + 4) = 1;
        *(int *)(arg0 + 0xc) = uVar2;
    }
    EIntr();
    return iVar1;
}
