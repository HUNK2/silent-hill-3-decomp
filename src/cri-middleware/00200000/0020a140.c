/* Field types and callback signatures are inferred from register use. */
extern void memset(int, int, int);

void mfci_clear_handle(int arg0)
{
    memset(arg0, 0, 0x38);
}
