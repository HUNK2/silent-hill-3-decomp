/* Field types and callback signatures are inferred from register use. */

void adxdec_set_history(unsigned char * object0, unsigned char * object1, unsigned char * object2)
{
    unsigned short value0;
    unsigned short value1;
    unsigned short value2;
    unsigned short value3;

    value0 = *(unsigned short *)(object1);
    *(short *)(object0 + 0x28) = value0;
    value1 = *(unsigned short *)(object2);
    *(short *)(object0 + 0x2a) = value1;
    value2 = *(unsigned short *)(object1 + 2);
    *(short *)(object0 + 0x2c) = value2;
    value3 = *(unsigned short *)(object2 + 2);
    *(short *)(object0 + 0x2e) = value3;
}
