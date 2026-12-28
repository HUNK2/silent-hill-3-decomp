/* Field types and callback signatures are inferred from register use. */
extern void srd_wait_current_read(void);

void htci_wait_disc_read(void)
{
    srd_wait_current_read();
}
