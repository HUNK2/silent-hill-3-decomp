/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_0036b8f8[];
extern void adxdec_init_pool(void);
extern void cri_key_init(void);
extern void memset(void *, int, int);

void adxb_init(void)
{
    adxdec_init_pool();
    cri_key_init();
    memset(D_0036b8f8, 0, 0xc80);
}
