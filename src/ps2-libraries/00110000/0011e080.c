/* Field types and callback signatures are inferred from register use. */

int mpeg_is_ref_buffer_empty(unsigned char * object0)
{
    unsigned char * value0;
    int value1;

    value0 = *(unsigned char * *)(object0 + 0x40);
    value1 = *(int *)(value0 + 4);
    return ((unsigned)value1 < 1);
}
