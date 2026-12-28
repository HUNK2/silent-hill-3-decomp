/* Field types and callback signatures are inferred from register use. */
extern void adxb_set_key_string(int, int);

void adxsjd_set_key_string(unsigned char * object0, int arg1)
{
    int value0;

    value0 = *(int *)(object0 + 4);
    adxb_set_key_string(value0, arg1);
}
