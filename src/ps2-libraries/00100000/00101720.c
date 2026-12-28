extern void _iEnableDmac(void);

void iEnableDmac(void)
{
    _iEnableDmac();
    sh3_ee_sync_loads();
}
