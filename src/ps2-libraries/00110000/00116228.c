/* The service-specific argument types are provisional. */
int gs_get_dxdy_offset(int a0, int a1, int a2, int a3)
{
    return sh3_ee_syscall(128, a0, a1, a2, a3);
}
