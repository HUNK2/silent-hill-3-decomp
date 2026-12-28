/* Field types and callback signatures are inferred from register use. */

void sceMpegSetDecodeMode(unsigned char * object0, int arg1, int arg2, int arg3)
{
    unsigned char * value0;

    value0 = *(unsigned char * *)(object0 + 0x40);
    *(int *)(value0 + 0x9c) = arg3;
    *(int *)(value0 + 0x94) = arg1;
    *(int *)(value0 + 0x98) = arg2;
}
