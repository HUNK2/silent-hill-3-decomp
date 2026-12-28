/* Field types and callback signatures are inferred from register use. */

void sif_cmd_on_set_sreg(unsigned char * object0, unsigned char * object1)
{
    int value0;
    unsigned char * value1;
    int value2;

    value0 = *(int *)(object0 + 16);
    value1 = *(unsigned char * *)(object1 + 28);
    value2 = *(int *)(object0 + 20);
    *(int *)((((unsigned)value0 * 4) + value1)) = value2;
}
