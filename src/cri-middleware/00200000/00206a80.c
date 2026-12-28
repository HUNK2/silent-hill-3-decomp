/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_0037a330[];
extern void memset(void *, int, int);

void dvci_clear_file_list(void)
{
    memset(D_0037a330, 0, 16);
}
