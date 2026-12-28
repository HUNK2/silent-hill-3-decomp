/* Field types and callback signatures are inferred from register use. */
extern void adxdec_get_history(int, unsigned char *, unsigned char *);
extern void adxdec_get_key(int, unsigned char *, unsigned char *, unsigned char *);

void adxb_save_decoder_state(unsigned char * object0)
{
    int value0;
    int value3;

    value0 = *(int *)(object0 + 8);
    adxdec_get_history(value0, (object0 + 0xa8), (object0 + 0xac));
    value3 = *(int *)(object0 + 8);
    adxdec_get_key(value3, (object0 + 0xa2), (object0 + 0xa4), (object0 + 0xa6));
}
