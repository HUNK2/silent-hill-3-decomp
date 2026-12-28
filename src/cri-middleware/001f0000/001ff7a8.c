/* Field types and callback signatures are inferred from register use. */
extern void adxsjd_set_pcm_callback(int, int, int);

void adxt_set_pcm_callback(unsigned char * object0, int arg1, int arg2)
{
    int value0;

    value0 = *(int *)(object0 + 4);
    adxsjd_set_pcm_callback(value0, arg1, arg2);
}
