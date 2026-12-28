/* Raw kernel service wrapper; argument roles are inferred at call sites. */
int kernel_osd_patch_copy(int a0, int a1, int a2, int a3)
{
    return sh3_ee_syscall(90, a0, a1, a2, a3);
}
