/* Raw argument and result registers. The calling interface is provisional. */
int kernel_alarm_get_entry_address(int a0, int a1, int a2, int a3)
{
    return sh3_ee_syscall(0x5b, a0, a1, a2, a3);
}
