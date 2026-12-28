/* Raw syscall argument and result words; the SDK signature is provisional. */
extern int _iDisableDmac(int, int, int, int);

int iDisableDmac(int a0, int a1, int a2, int a3)
{
    int result = _iDisableDmac(a0, a1, a2, a3);
    sh3_ee_sync_loads();
    return result;
}
