/* Field types and callback signatures are inferred from register use. */
extern void ps2rna_set_out_pan(int, int, int);

void adxrna_set_pan(int arg0, int arg1, int arg2)
{
    ps2rna_set_out_pan(arg0, arg1, arg2);
}
