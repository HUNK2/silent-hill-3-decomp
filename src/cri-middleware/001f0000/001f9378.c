/* Field types and callback signatures are inferred from register use. */
extern void ADXF_ReadSj32(int, int, int);

void adxf_read_sj(int arg0, int arg1, int arg2)
{
    ADXF_ReadSj32(arg0, arg1, arg2);
}
