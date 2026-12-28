/* Field types and callback signatures are inferred from register use. */
extern void adxb_set_ahx_input_sj(int);
extern void adxb_set_mpeg_input_sj(int, int);

void adxsjd_set_input_sj(unsigned char * object0, int arg1)
{
    int value0;
    int value3;

    *(int *)(object0 + 8) = arg1;
    value0 = *(int *)(object0 + 4);
    adxb_set_ahx_input_sj(value0);
    value3 = *(int *)(object0 + 4);
    adxb_set_mpeg_input_sj(value3, arg1);
}
