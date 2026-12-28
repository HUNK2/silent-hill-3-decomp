/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_00386eb4[];
extern int dtx_finish(void);

void sjrmt_finish(void)
{
    (*(int *)(D_00386eb4)) = (*(int *)(D_00386eb4)) + -1;
    if ((*(int *)(D_00386eb4)) == 0) {
        dtx_finish();
        return;
    }
}
