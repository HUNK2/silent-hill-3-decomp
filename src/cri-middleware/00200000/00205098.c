/* Field types and callback signatures are inferred from register use. */

void dtx_clear_callbacks(unsigned char * object0)
{
    *(int *)(object0 + 0x2c) = 0;
    *(int *)(object0 + 0x20) = 0;
    *(int *)(object0 + 0x24) = 0;
    *(int *)(object0 + 0x28) = 0;
}
