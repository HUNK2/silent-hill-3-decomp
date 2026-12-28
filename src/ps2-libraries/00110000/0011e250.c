/* Field types and callback signatures are inferred from register use. */

int mpeg_set_broken_link(unsigned char * object0, int arg1)
{
    unsigned char * value0;
    int value1;

    value0 = *(unsigned char * *)(object0 + 0x40);
    value1 = *(int *)(value0 + 0xe8);
    *(int *)(value0 + 0xe8) = arg1;
    return value1;
}
