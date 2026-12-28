/* Field types and callback signatures are inferred from register use. */
extern void ps2rna_get_time(int, int, int);

void adxrna_get_time(int arg0, int arg1, int arg2)
{
    ps2rna_get_time(arg0, arg1, arg2);
}
