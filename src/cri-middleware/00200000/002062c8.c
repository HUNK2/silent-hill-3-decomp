/* Field types and callback signatures are inferred from register use. */
extern int dvci_find_file_size(int);

int dvci_get_file_size_low(int arg0)
{
    return dvci_find_file_size(arg0);
}
