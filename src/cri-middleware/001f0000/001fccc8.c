/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_00377688[];
extern void memset(void *, int, int);

int adxstm_init(void)
{
    memset(D_00377688, 0, 0xb40);
    return 1;
}
