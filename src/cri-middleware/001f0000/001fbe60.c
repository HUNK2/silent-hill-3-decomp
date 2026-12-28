/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_00376cb0[];
extern void adxb_init(void);
extern void memset(void *, int, int);

void adxsjd_init(void)
{
    adxb_init();
    memset(D_00376cb0, 0, 0x9c0);
}
