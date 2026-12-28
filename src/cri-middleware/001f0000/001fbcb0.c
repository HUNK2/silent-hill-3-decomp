/* Field types and callback signatures are inferred from register use. */
extern int ps2rna_get_free_samples(int);

int adxrna_get_num_room(int arg0)
{
    return ps2rna_get_free_samples(arg0);
}
