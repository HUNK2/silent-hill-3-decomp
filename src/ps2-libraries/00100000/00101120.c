/* Field types and callback signatures are inferred from register use. */
extern unsigned char * __errno(void);

int FUN_00101120(void)
{
    unsigned char * result0;

    result0 = __errno();
    *(int *)(result0) = 5;
    return -1;
}
