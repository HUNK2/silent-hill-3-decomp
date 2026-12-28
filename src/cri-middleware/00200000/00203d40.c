/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_003785f8[];
extern void srd_wait_request(void *);

void srd_wait_current_read(void)
{
    srd_wait_request(D_003785f8);
}
