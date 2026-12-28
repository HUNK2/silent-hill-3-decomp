/* Field types and callback signatures are inferred from register use. */

void mpeg_set_next_pts(unsigned char * object0, long long arg1)
{
    unsigned char * value0;

    value0 = *(unsigned char * *)(object0 + 0x40);
    *(int *)(value0 + 0xf8) = 1;
    *(long long *)(value0 + 0xf0) = arg1;
}
