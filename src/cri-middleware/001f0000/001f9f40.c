/* Field types and callback signatures are inferred from register use. */
extern void cri_error_report(int);

void adxt_on_rna_error(int arg0, int arg1)
{
    cri_error_report(arg1);
}
