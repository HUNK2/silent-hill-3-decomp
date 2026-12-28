/* The service-specific argument types are provisional. */
int GsPutIMR(int a0, int a1, int a2, int a3)
{
    return sh3_ee_syscall(113, a0, a1, a2, a3);
}
