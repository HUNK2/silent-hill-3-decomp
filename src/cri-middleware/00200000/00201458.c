/* Field types and callback signatures are inferred from register use. */
extern void memset(unsigned char *, int, int);

void adxdec_destroy(unsigned char * object0)
{
    if (object0 != 0) {
        *(int *)(object0) = 0;
        memset(object0, 0, 0x3c);
        return;
    }
}
