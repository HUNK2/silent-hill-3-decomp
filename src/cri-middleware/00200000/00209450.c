/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern unsigned char D_003c3278[];
extern int lsc_report_error(int, ...);

int lsc_get_stat(int arg0)
{
    int iVar1;

    if (arg0 == 0) {
        lsc_report_error((int)D_003c3278);
        iVar1 = -1;
    }
    else {
        iVar1 = (int)*(signed char *)(arg0 + 1);
    }
    return iVar1;
}
