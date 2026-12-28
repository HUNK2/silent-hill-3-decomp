/* Field types and callback signatures are inferred from register use. */
extern unsigned char * FUN_001107f8(int, int);

unsigned char * FUN_00110c48(int arg0, int arg1)
{
    unsigned char * result0;

    result0 = FUN_001107f8(arg0, 1);
    *(int *)(result0 + 20) = arg1;
    *(int *)(result0 + 16) = 1;
    return result0;
}
