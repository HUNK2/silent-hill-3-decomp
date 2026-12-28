/* Field types and callback signatures are inferred from register use. */

void adxstm_set_end_callback(unsigned char * object0, int arg1, int arg2)
{
    *(int *)(object0 + 0x3c) = arg2;
    *(int *)(object0 + 0x38) = arg1;
}
