/* Ghidra draft. Types, field offsets and prototypes are provisional. */

int adxdec_entry_mono(int arg0,int arg1,int arg2,int arg3)
{
    if (*(int *)(arg0 + 0xc) == 0) {
        *(int *)(arg0 + 0x18) = arg1;
        *(int *)(arg0 + 0x1c) = arg2;
        *(int *)(arg0 + 0x20) = arg3;
        *(int *)(arg0 + 0x14) = 1;
        *(int *)(arg0 + 0x24) = 0;
        return 1;
    }
    return 0;
}
