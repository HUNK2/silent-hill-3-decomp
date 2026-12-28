/* Field types and callback signatures are inferred from register use. */
extern void adxstm_seek(unsigned char *, int);

void adxstm_set_start_sector(unsigned char * object0, int arg1)
{
    *(int *)(object0 + 16) = arg1;
    adxstm_seek(object0, 0);
}
