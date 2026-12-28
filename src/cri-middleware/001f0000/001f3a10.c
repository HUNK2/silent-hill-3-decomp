/* Field types and callback signatures are inferred from register use. */
extern void adxb_exec_aiff_pcm8(unsigned char *);
extern void adxb_exec_aiff_pcm16(unsigned char *);

void adxb_exec_aiff(unsigned char * object0)
{
    short value0;

    value0 = *(short *)(object0 + 0x9a);
    if (value0 == 1) {
        adxb_exec_aiff_pcm8(object0);
        return;
    }
    adxb_exec_aiff_pcm16(object0);
}
