/* Field types and callback signatures are inferred from register use. */

int ps2rna_get_out_pan(unsigned char * object0, int arg1)
{
    int value0;

    value0 = *(int *)((((unsigned)arg1 * 4) + object0) + 0x38);
    return value0;
}
