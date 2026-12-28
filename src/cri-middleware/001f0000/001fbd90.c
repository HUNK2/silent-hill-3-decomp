/* Field types and callback signatures are inferred from register use. */
extern void PS2RNA_SetBitPerSmpl(int, int);

void adxrna_set_bits_per_sample(int arg0, int arg1)
{
    PS2RNA_SetBitPerSmpl(arg0, arg1);
}
