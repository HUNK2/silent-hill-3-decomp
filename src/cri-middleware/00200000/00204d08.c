/* Field types and callback signatures are inferred from register use. */

void dtr_start(unsigned char * object0)
{
    *(int *)(object0 + 0x3c) = 0;
    *(signed char *)(object0 + 1) = 1;
}
