/* Field types and callback signatures are inferred from register use. */
extern void adxb_set_ahx_max_samples(int, int);
extern void adxb_set_mpeg_max_samples(int, int);

void adxsjd_set_max_decode_samples(unsigned char * object0, int arg1)
{
    int value0;
    int value3;

    *(int *)(object0 + 0x38) = arg1;
    value0 = *(int *)(object0 + 4);
    adxb_set_ahx_max_samples(value0, arg1);
    value3 = *(int *)(object0 + 4);
    adxb_set_mpeg_max_samples(value3, arg1);
}
