/* Field types and callback signatures are inferred from register use. */
extern void SVM_SetCbSvrId(int, int, int, int);

void adxm_set_server6_callback(int arg0, int arg1)
{
    SVM_SetCbSvrId(6, 0, arg0, arg1);
}
