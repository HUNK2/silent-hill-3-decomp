/* Field types and callback signatures are inferred from register use. */
extern int ps2rna_get_num_samples(int);

int adxrna_get_num_data(int arg0)
{
    return ps2rna_get_num_samples(arg0);
}
