/* Field types and callback signatures are inferred from register use. */
extern void memset(int, int, int);

void adxstm_clear_handle(int arg0)
{
    memset(arg0, 0, 0x48);
}
