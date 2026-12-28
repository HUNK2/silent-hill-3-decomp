/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int D_003494f8;
extern int tty_open(void);
extern int tty_read_line(int, int);

int read(int arg0,int arg1,int arg2)
{
    int iVar1;

    if (arg0 == 0) {
        if (D_003494f8 == 0) {
            iVar1 = tty_open();
            if (iVar1 == 0) goto block_00101100;
            D_003494f8 = 1;
        }
        iVar1 = tty_read_line(arg1,arg2);
    }
    else {
block_00101100:
        iVar1 = -1;
    }
    return iVar1;
}
