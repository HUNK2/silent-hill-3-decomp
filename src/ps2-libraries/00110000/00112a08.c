/* Field types and callback signatures are inferred from register use. */
extern void _close_r(int, short);

void __sclose(unsigned char * object0)
{
    short value0;
    int value1;

    value0 = *(short *)(object0 + 14);
    value1 = *(int *)(object0 + 0x54);
    _close_r(value1, value0);
}
