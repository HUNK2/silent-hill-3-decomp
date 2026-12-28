/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_0034d0e0[];
extern unsigned char D_003bc1d0;
extern void strcpy(unsigned char *, int);

void scePad2StateIntToStr(int arg0, unsigned char * object1)
{
    int value0;
    unsigned char value3;

    if (((unsigned)arg0 < 4) != 0) {
        value0 = *(int *)((((unsigned)arg0 * 4) + D_0034d0e0));
        strcpy(object1, value0);
        return;
    }
    value3 = D_003bc1d0;
    *(signed char *)(object1) = value3;
}
