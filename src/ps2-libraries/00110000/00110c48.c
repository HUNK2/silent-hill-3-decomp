/* Field types and callback signatures are inferred from register use. */
extern unsigned char * _Balloc(int, int);

unsigned char * libc_i2b(int arg0, int arg1)
{
    unsigned char * result0;

    result0 = _Balloc(arg0, 1);
    *(int *)(result0 + 20) = arg1;
    *(int *)(result0 + 16) = 1;
    return result0;
}
