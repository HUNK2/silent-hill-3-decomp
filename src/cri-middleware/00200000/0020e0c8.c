/* Field types and callback signatures are inferred from register use. */

void sjx_advance_serial(unsigned char * object0)
{
    unsigned short value0;

    value0 = *(unsigned short *)(object0 + 2);
    *(short *)(object0 + 2) = (value0 + 1);
}
