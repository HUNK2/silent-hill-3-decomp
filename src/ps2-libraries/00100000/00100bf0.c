/* Raw EE argument and return registers. */
int kernel_expand_scratch_pad_stub(int a0, int a1, int a2, int a3)
{
    return sh3_ee_syscall(89, a0, a1, a2, a3);
}
