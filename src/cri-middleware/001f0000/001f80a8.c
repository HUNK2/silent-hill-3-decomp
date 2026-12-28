/* Field types and callback signatures are inferred from register use. */
extern int D_0036c590;
extern int D_0036c594;
extern void svm_set_error_callback(int, int);

void cri_error_set_callback(int arg0, int arg1)
{
    D_0036c590 = arg0;
    D_0036c594 = arg1;
    svm_set_error_callback(arg0, arg1);
}
