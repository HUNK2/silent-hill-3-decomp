/* Field types and callback signatures are inferred from register use. */

int sceDmaRestart(unsigned char * object0, int arg1)
{
    int value0;

    value0 = *(int *)(object0);
    *(int *)(object0) = arg1;
    return (((unsigned)value0 >> 8) & 1);
}
