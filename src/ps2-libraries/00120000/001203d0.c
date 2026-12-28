/* Field types and callback signatures are inferred from register use. */

int sceVif1PkReserve(unsigned char * object0, int arg1)
{
    int value0;

    value0 = *(int *)(object0);
    *(int *)(object0) = (value0 + ((unsigned)arg1 * 4));
    return value0;
}
