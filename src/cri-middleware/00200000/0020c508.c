/* Field types and callback signatures are inferred from register use. */

void sj_ring_reset(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0 + 0x20);
    *(int *)(object0 + 0x34) = 0;
    *(int *)(object0 + 16) = value0;
    *(int *)(object0 + 12) = 0;
    *(int *)(object0 + 20) = 0;
    *(int *)(object0 + 24) = 0;
    *(int *)(object0 + 0x28) = 0;
    *(int *)(object0 + 0x2c) = 0;
    *(int *)(object0 + 0x30) = 0;
}
