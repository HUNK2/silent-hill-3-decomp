/* Field types and callback signatures are inferred from register use. */
extern void cri_error_report(int);

void adx_on_dvd_fs_error(int arg0, int arg1)
{
    cri_error_report(arg1);
}
