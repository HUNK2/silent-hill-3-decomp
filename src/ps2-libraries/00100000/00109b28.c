/* The service-specific argument types are provisional. */
int kernel_exec_args_set_syscall(int a0, int a1, int a2, int a3)
{
    return sh3_ee_syscall(116, a0, a1, a2, a3);
}
