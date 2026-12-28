/* Field types and callback signatures are inferred from register use. */
extern void ps2rna_finish(void);

void adxrna_finish(void)
{
    ps2rna_finish();
}
