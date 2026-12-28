/* Field types and callback signatures are inferred from register use. */
extern int adxb_get_total_samples(int);

int adxsjd_get_total_samples(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0 + 4);
    return adxb_get_total_samples(value0);
}
