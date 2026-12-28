/* Field types and callback signatures are inferred from register use. */
extern void cvFsSeek(int, int, int);
extern int cvFsTell(int);

int adxstm_seek(unsigned char * object0, int arg1)
{
    int value0;
    int value1;
    int value4;
    int result5;
    int value7;

    value0 = *(int *)(object0 + 16);
    value1 = *(int *)(object0 + 8);
    cvFsSeek(value1, (value0 + arg1), 0);
    value4 = *(int *)(object0 + 8);
    result5 = cvFsTell(value4);
    value7 = *(int *)(object0 + 16);
    return (result5 - value7);
}
