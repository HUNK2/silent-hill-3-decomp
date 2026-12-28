/* Field types and callback signatures are inferred from register use. */
extern int adxstm_tell(unsigned char *);

int adxstm_get_sectors_read(unsigned char * object0, unsigned char * object1)
{
    int result0;
    int value2;

    result0 = adxstm_tell(object0);
    value2 = *(int *)(object0 + 12);
    *(int *)(object1) = (result0 - value2);
    return 1;
}
