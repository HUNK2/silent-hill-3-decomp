/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_0037a8f0[];
extern void memset(void *, int, int);

void htci_clear_file_list(void)
{
    memset(D_0037a8f0, 0, 16);
}
