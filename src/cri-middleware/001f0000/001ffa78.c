/* Field types and callback signatures are inferred from register use. */
extern void adx_set_mono_mixdown(int);

void adxt_set_output_mono(int arg0)
{
    adx_set_mono_mixdown(arg0);
}
