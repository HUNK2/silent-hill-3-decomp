/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_003c1330[];
extern int cri_error_report(int);

unsigned ADXT_IsCompleted(int arg0)
{
    unsigned uVar1;

    if (arg0 == 0) {
        cri_error_report((int)D_003c1330);
        uVar1 = 0xffffffff;
    }
    else {
        uVar1 = (unsigned)(*(signed char *)((int)arg0 + 1) == '\x05');
    }
    return uVar1;
}
