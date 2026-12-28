/* Field types and callback signatures are inferred from register use. */
extern void adxdec_set_history(int, unsigned char *, unsigned char *);
extern void adxdec_set_key(int, short, short, short);

void adxb_restore_decoder_state(unsigned char * object0)
{
    int value0;
    int value3;
    short value4;
    short value5;
    short value6;

    value0 = *(int *)(object0 + 8);
    adxdec_set_history(value0, (object0 + 0xa8), (object0 + 0xac));
    value3 = *(int *)(object0 + 8);
    value4 = *(short *)(object0 + 0xa6);
    value5 = *(short *)(object0 + 0xa2);
    value6 = *(short *)(object0 + 0xa4);
    adxdec_set_key(value3, value5, value6, value4);
}
