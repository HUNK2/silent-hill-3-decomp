/* Field types and callback signatures are inferred from register use. */

void adxsjd_set_pcm_callback(unsigned char * object0, int arg1, int arg2)
{
    *(int *)(object0 + 0x54) = arg2;
    *(int *)(object0 + 0x50) = arg1;
}
