/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_00378228[];
extern void memset(void *, int, int);

void adxdec_finish_pool(void)
{
    memset(D_00378228, 0, 0x3c0);
}
