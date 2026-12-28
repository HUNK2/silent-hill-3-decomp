/* Field types and callback signatures are inferred from register use. */
extern int D_00377678;
extern int D_0037767c;

void adxstm_set_handle_count(int arg0)
{
    D_00377678 = (0x28 - arg0);
    D_0037767c = arg0;
}
