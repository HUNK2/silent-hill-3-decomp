/* Field types and callback signatures are inferred from register use. */

void mpeg_reset_default_pts_gap(unsigned char * object0)
{
    unsigned char * value0;

    value0 = *(unsigned char * *)(object0 + 0x40);
    *(long long *)(value0 + 0x78) = 0;
    *(int *)(value0 + 0x70) = 0;
}
