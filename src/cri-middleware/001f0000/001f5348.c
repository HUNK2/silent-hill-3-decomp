/* Field types and callback signatures are inferred from register use. */

void adxb_start_decode(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0 + 4);
    if (value0 == 0) {
        *(int *)(object0 + 4) = 1;
    }
}
