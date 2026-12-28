/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_003bfdf8[];
extern int memcmp(int, void *, int);

int adxb_is_spsd(int arg0)
{
    int result0;

    result0 = memcmp(arg0, D_003bfdf8, 4);
    return ((unsigned)result0 < 1);
}
