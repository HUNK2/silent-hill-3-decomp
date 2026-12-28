/* Raw EE argument and return registers. */
int iChangeThreadPriority(int a0, int a1, int a2, int a3)
{
    return sh3_ee_syscall(-42, a0, a1, a2, a3);
}
