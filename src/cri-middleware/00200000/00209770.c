/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern unsigned char D_003c3278[];
extern int lsc_report_error(int, ...);

int lsc_get_min_buffer_bytes(int arg0)
{
    int iVar1;

    if (arg0 == 0) {
        lsc_report_error((int)D_003c3278);
        iVar1 = -1;
    }
    else {
        iVar1 = *(int *)(arg0 + 0x14);
    }
    return iVar1;
}
