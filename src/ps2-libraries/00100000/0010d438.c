/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern unsigned char D_01f6d5e8[];
extern int libc_close_stub(int);

int _close_r(int arg0,int arg1)
{
    int iVar1;

    (*(int *)(D_01f6d5e8)) = 0;
    iVar1 = libc_close_stub(arg1);
    if ((iVar1 == -1) && ((*(int *)(D_01f6d5e8)) != 0)) {
        *(int *)arg0 = (*(int *)(D_01f6d5e8));
    }
    return iVar1;
}
