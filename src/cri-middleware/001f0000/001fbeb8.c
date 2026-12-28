/* Field meanings are provisional; offsets follow the observed initialization. */
void adxsjd_clear_counters(unsigned char *p)
{
    *(int *)(p + 0x3c) = -1;
    *(int *)(p + 0x38) = 0x7fffffff;
    *(int *)(p + 0x98) = 0;
    *(int *)(p + 0x2c) = 0;
    *(int *)(p + 0x30) = 0;
    *(int *)(p + 0x34) = 0;
    *(int *)(p + 0x40) = 0;
    *(int *)(p + 0x44) = 0;
    p[3] = 0;
}
