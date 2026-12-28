/* Field types and callback signatures are inferred from register use. */
extern void ps2rna_set_out_vol(int, int);

void adxrna_set_volume(int arg0, int arg1)
{
    ps2rna_set_out_vol(arg0, arg1);
}
