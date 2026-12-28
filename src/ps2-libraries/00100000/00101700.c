extern int _iDisableIntc(int);

int iDisableIntc(int cause)
{
    int result = _iDisableIntc(cause);
    sh3_ee_sync_loads();
    return result;
}
