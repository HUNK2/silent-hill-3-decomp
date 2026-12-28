/* Ghidra draft. Types, field offsets and prototypes are provisional. */

void ps2rna_set_out_pan(int arg0,int arg1,int arg2)
{
    int iVar1;

    iVar1 = -0xf;
    if (-0x10 < arg2) {
        iVar1 = arg2;
    }
    if (0xf < iVar1) {
        iVar1 = 0xf;
    }
    *(int *)(arg1 * 4 + arg0 + 0x38) = iVar1;
}
