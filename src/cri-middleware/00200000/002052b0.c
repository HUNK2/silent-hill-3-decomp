/* Field types and callback signatures are inferred from register use. */

void dtx_set_receive_callback(unsigned char * object0, int arg1, int arg2)
{
    *(int *)(object0 + 0x24) = arg2;
    *(int *)(object0 + 0x20) = arg1;
}
