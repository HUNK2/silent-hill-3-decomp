/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int D_003494f8;
extern int tty_open(void);
extern int tty_write_packet(int, int);

int write(int arg0,int arg1,int arg2)
{
    int iVar1;

    if (arg0 - 1U < 2) {
        if (D_003494f8 == 0) {
            iVar1 = tty_open();
            if (iVar1 == 0) goto block_00101088;
            D_003494f8 = 1;
        }
        iVar1 = tty_write_packet(arg1,arg2);
    }
    else {
block_00101088:
        iVar1 = -1;
    }
    return iVar1;
}
