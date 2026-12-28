/* Field types and callback signatures are inferred from register use. */
extern int htCiGetFileSize(int);

int htci_get_file_size64(int arg0)
{
    return htCiGetFileSize(arg0);
}
