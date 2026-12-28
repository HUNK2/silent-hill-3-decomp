/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int Exit(int);

int libc_exit_if_first_is_one(int arg0,int arg1)
{
    if (arg0 == 1) {
        Exit(arg1);
    }
    return 0;
}
