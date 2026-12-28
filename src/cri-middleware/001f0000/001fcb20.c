/* Field types and callback signatures are inferred from register use. */
extern int adxb_get_channels(int);

int adxsjd_get_num_channels(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0 + 4);
    return adxb_get_channels(value0);
}
