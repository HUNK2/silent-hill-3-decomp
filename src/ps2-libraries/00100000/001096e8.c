int EIntr(void)
{
    unsigned previous = sh3_status_read() & 0x10000u;
    sh3_status_enable();
    return previous != 0;
}
