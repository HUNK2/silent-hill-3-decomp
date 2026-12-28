/* Raw kernel service wrapper; argument roles are inferred at call sites. */
int FUN_00100b90(int a0, int a1, int a2, int a3)
{
    return sh3_ee_syscall(-83, a0, a1, a2, a3);
}
