/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_003c3000[];
extern int htci_call_error_callback(int, int);

int htci_get_num_transfer(int arg0)
{
    int iVar1;

    if (arg0 == 0) {
        htci_call_error_callback(0,(int)D_003c3000);
        iVar1 = 0;
    }
    else if (*(signed char *)((int)arg0 + 2) == '\x01') {
        iVar1 = *(int *)((int)arg0 + 0x28) << 0xb;
    }
    else {
        iVar1 = 0;
    }
    return iVar1;
}
