/* Field types and callback signatures are inferred from register use. */
extern signed char D_01f1e220;
extern int strlen(void *);
extern void memcpy(unsigned char *, void *, int);

void cvfs_copy_default_device(unsigned char * object0)
{
    int result0;
    signed char value2;

    result0 = strlen(&D_01f1e220);
    value2 = D_01f1e220;
    if (value2 == 0) {
        *(signed char *)(object0) = 0;
        return;
    }
    memcpy(object0, &D_01f1e220, (result0 + 1));
}
