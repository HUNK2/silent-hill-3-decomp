/* Field types and callback signatures are inferred from register use. */
extern void svm_set_error_callback(int, int);

void adxm_set_error_callback(int arg0, int arg1)
{
    svm_set_error_callback(arg0, arg1);
}
