/* Field types and callback signatures are inferred from register use. */
extern void ps2rna_set_sfreq(int, int);

void adxrna_set_sampling_rate(int arg0, int arg1)
{
    ps2rna_set_sfreq(arg0, arg1);
}
