/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern unsigned char D_003c3278[];
extern int lsc_report_error(int, ...);

void lsc_set_pause(int arg0,int arg1)
{
    if (arg0 == 0) {
        lsc_report_error((int)D_003c3278);
        return;
    }
    if (arg1 == 1) {
        *(unsigned char *)(arg0 + 4) = 1;
    }
    else {
        *(unsigned char *)(arg0 + 4) = 0;
    }
}
