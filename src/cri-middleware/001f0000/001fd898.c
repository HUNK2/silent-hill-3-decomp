/* Field types and callback signatures are inferred from register use. */
extern int cvFsGetStat(int);

void adxstm_get_file_stat(unsigned char * object0, unsigned char * object1)
{
    int value0;
    int result1;

    value0 = *(int *)(object0 + 8);
    result1 = cvFsGetStat(value0);
    *(int *)(object1) = result1;
}
