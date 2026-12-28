/* Raw kernel ABI. Service-specific parameter types are provisional. */
int FUN_00100640(int a0, int a1, int a2, int a3)
{
    return sh3_ee_syscall(0, a0, a1, a2, a3);
}
