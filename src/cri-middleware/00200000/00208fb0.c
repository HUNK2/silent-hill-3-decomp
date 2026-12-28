/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int lsc_stop(int);
extern int memset(int, int, int);

void lsc_destroy(int arg0)
{
    if (arg0 != 0) {
        lsc_stop(arg0);
        *(unsigned char *)arg0 = 0;
        memset(arg0,0,0x238);
        return;
    }
}
