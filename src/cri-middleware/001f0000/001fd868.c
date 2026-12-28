/* Field types and callback signatures are inferred from register use. */

int adxstm_set_max_read_sectors(unsigned char * object0, int arg1)
{
    *(int *)(object0 + 0x2c) = arg1;
    return 1;
}
