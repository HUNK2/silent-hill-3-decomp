/* Raw syscall argument and result words; the SDK signature is provisional. */
extern int _iEnableIntc(int, int, int, int);

int iEnableIntc(int a0, int a1, int a2, int a3)
{
    int result = _iEnableIntc(a0, a1, a2, a3);
    sh3_ee_sync_loads();
    return result;
}
