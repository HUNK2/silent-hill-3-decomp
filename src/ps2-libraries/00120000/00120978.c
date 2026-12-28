/* Field types and callback signatures are inferred from register use. */
extern int scf_byte_to_bcd(unsigned char);

void scf_clock_to_bcd(unsigned char * object0)
{
    unsigned char value0;
    int result1;
    unsigned char value3;
    int result4;
    unsigned char value6;
    int result7;
    unsigned char value9;
    int result10;
    unsigned char value12;
    int result13;
    unsigned char value15;
    int result16;

    value0 = *(unsigned char *)(object0 + 7);
    result1 = scf_byte_to_bcd(value0);
    value3 = *(unsigned char *)(object0 + 6);
    *(signed char *)(object0 + 7) = result1;
    result4 = scf_byte_to_bcd(value3);
    value6 = *(unsigned char *)(object0 + 5);
    *(signed char *)(object0 + 6) = result4;
    result7 = scf_byte_to_bcd(value6);
    value9 = *(unsigned char *)(object0 + 3);
    *(signed char *)(object0 + 5) = result7;
    result10 = scf_byte_to_bcd(value9);
    value12 = *(unsigned char *)(object0 + 2);
    *(signed char *)(object0 + 3) = result10;
    result13 = scf_byte_to_bcd(value12);
    value15 = *(unsigned char *)(object0 + 1);
    *(signed char *)(object0 + 2) = result13;
    result16 = scf_byte_to_bcd(value15);
    *(signed char *)(object0 + 1) = result16;
}
