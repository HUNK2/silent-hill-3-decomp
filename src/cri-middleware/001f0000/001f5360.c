/* Field types and callback signatures are inferred from register use. */
extern void adxdec_stop(int);

void adxb_stop(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0 + 8);
    adxdec_stop(value0);
    *(int *)(object0 + 4) = 0;
}
