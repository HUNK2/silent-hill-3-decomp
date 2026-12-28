/* Field types and callback signatures are inferred from register use. */

void dtx_set_send_callback(unsigned char * object0, int arg1, int arg2)
{
    *(int *)(object0 + 0x2c) = arg2;
    *(int *)(object0 + 0x28) = arg1;
}
