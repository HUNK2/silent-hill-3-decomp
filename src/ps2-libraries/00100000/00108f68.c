/* Raw argument and result registers. The calling interface is provisional. */
int kernel_tlbfunc_set_syscall(int a0, int a1, int a2, int a3)
{
    return sh3_ee_syscall(0x74, a0, a1, a2, a3);
}
