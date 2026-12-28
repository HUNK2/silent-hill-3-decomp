/* The stub leaves a fallback value in the selected global slot when available. */
extern int D_01f6d5e8;
extern int libc_lseek_stub(unsigned, unsigned, unsigned);

int _lseek_r(int *fallback, unsigned a, unsigned b, unsigned c)
{
    int result;
    D_01f6d5e8 = 0;
    result = libc_lseek_stub(a, b, c);
    if (result == -1 && D_01f6d5e8 != 0)
        *fallback = D_01f6d5e8;
    return result;
}
