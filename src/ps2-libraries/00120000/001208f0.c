/* Convert the packed decimal digits to an unsigned byte. */
unsigned char scf_bcd_to_byte(unsigned char x)
{
    int tens = x >> 4;
    return x - sh3_gmult_low(tens, 6);
}
