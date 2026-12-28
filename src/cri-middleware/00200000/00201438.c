/* Field types and callback signatures are inferred from register use. */

void adxdec_get_key(unsigned char * object0, unsigned char * object1, unsigned char * object2, unsigned char * object3)
{
    unsigned short value0;
    unsigned short value1;
    unsigned short value2;

    value0 = *(unsigned short *)(object0 + 0x34);
    *(short *)(object1) = value0;
    value1 = *(unsigned short *)(object0 + 0x36);
    *(short *)(object2) = value1;
    value2 = *(unsigned short *)(object0 + 0x38);
    *(short *)(object3) = value2;
}
