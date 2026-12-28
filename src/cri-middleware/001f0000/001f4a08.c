/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_0036b8f8[];
extern void adxdec_finish_pool(void);
extern void cri_key_finish(void);
extern void memset(void *, int, int);

void adxb_finish(void)
{
    adxdec_finish_pool();
    cri_key_finish();
    memset(D_0036b8f8, 0, 0xc80);
}
