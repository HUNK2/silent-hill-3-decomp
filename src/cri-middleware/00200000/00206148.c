/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_003c2b48[];
extern int dvci_call_error_callback(int, int);

int dvci_get_num_transfer(int arg0)
{
    int iVar1;

    if (arg0 == 0) {
        dvci_call_error_callback(0,(int)D_003c2b48);
        iVar1 = 0;
    }
    else if (*(signed char *)((int)arg0 + 2) == '\x01') {
        iVar1 = *(int *)((int)arg0 + 0x14) << 0xb;
    }
    else {
        iVar1 = 0;
    }
    return iVar1;
}
