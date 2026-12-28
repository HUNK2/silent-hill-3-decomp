/* The kernel call consumes the first input word. The SDK types are provisional. */
extern int DIntr(void);
extern void EIntr(void);
extern int _DisableIntc(int);

int DisableIntc(int input)
{
    unsigned enabled = sh3_status_read();
    int result;
    enabled &= 0x10000u;
    if (enabled)
        DIntr();

    result = _DisableIntc(input);
    sh3_ee_sync_loads();
    if (enabled)
        EIntr();
    return result;
}
