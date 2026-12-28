/* Field types and callback signatures are inferred from register use. */
extern void dvci_is_file_cached(int);

void adx_is_dvd_file_cached(int arg0)
{
    dvci_is_file_cached(arg0);
}
