/* Field types and callback signatures are inferred from register use. */

void adxsjd_set_trap_callback(unsigned char * object0, int arg1, int arg2)
{
    *(int *)(object0 + 0x4c) = arg2;
    *(int *)(object0 + 0x48) = arg1;
}
