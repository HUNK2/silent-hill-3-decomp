/* Field types and callback signatures are inferred from register use. */
extern void htci_is_file_cached(int);

void adx_is_host_file_cached(int arg0)
{
    htci_is_file_cached(arg0);
}
