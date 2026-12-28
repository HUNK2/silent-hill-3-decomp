/* The service-specific argument types are provisional. */
int SignalSema(int a0, int a1, int a2, int a3)
{
    return sh3_ee_syscall(66, a0, a1, a2, a3);
}
