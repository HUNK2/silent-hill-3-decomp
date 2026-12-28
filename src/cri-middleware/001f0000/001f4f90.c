/* Field types and callback signatures are inferred from register use. */

void adxb_set_output_request_cb(unsigned char * object0, int arg1, int arg2)
{
    *(int *)(object0 + 0x7c) = arg2;
    *(int *)(object0 + 0x78) = arg1;
}
