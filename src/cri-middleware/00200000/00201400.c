/* Field types and callback signatures are inferred from register use. */

void adxdec_get_history(unsigned char * object0, unsigned char * object1, unsigned char * object2)
{
    unsigned short value0;
    unsigned short value1;
    unsigned short value2;
    unsigned short value3;

    value0 = *(unsigned short *)(object0 + 0x28);
    *(short *)(object1) = value0;
    value1 = *(unsigned short *)(object0 + 0x2a);
    *(short *)(object2) = value1;
    value2 = *(unsigned short *)(object0 + 0x2c);
    *(short *)(object1 + 2) = value2;
    value3 = *(unsigned short *)(object0 + 0x2e);
    *(short *)(object2 + 2) = value3;
}
