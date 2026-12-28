/* Ghidra draft. Types, field offsets and prototypes are provisional. */

void dma_clear_bytes(unsigned char *arg0,int arg1)
{
    int iVar1;

    iVar1 = (int)arg1 + -1;
    if (arg1 != 0) {
        do {
            *arg0 = 0;
            iVar1 = iVar1 + -1;
            arg0 = arg0 + 1;
        } while (iVar1 != -1);
    }
}
