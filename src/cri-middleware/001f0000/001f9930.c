/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_003c0368[];
extern int cri_error_report(int);

int ADXF_Tell(int arg0)
{
    int uVar1;

    if (arg0 == 0) {
        cri_error_report((int)D_003c0368);
        uVar1 = 0xfffffffd;
    }
    else {
        uVar1 = *(int *)((int)arg0 + 0x14);
    }
    return uVar1;
}
