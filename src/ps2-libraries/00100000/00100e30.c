int isceSifSetDma(int a0, int a1, int a2, int a3)
{
    return sh3_ee_syscall(-0x77, a0, a1, a2, a3);
}
