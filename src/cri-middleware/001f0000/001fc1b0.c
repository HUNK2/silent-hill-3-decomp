/* Field types and callback signatures are inferred from register use. */
extern void adxb_stop(int);

void adxsjd_stop(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0 + 4);
    adxb_stop(value0);
    *(signed char *)(object0 + 1) = 0;
}
