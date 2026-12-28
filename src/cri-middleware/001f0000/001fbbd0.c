/* Field types and callback signatures are inferred from register use. */
extern int ps2rna_create(int, int);

int adxrna_create(int arg0, int arg1)
{
    return ps2rna_create(arg0, arg1);
}
