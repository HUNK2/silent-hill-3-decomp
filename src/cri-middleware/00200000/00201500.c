/* Field types and callback signatures are inferred from register use. */

void adxdec_start(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0 + 12);
    if (value0 == 0) {
        *(int *)(object0 + 16) = 0;
        *(int *)(object0 + 12) = 1;
    }
}
