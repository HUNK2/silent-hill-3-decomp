/* Field types and callback signatures are inferred from register use. */
extern void ADXSTM_OpenFnameRangeExRt(int, int, int, int, int);

void adxstm_open_fname_range_rt(int arg0, int arg1, int arg2, int arg3)
{
    ADXSTM_OpenFnameRangeExRt(arg0, 0, arg1, arg2, arg3);
}
