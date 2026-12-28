/* Field types and callback signatures are inferred from register use. */
extern int adxb_get_sample_bits(int);

int adxsjd_get_output_bits_per_sample(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0 + 4);
    return adxb_get_sample_bits(value0);
}
