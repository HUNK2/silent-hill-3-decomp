/* Field types and callback signatures are inferred from register use. */
extern void cri_error_set_callback(int, int);

void adxt_set_error_callback(int arg0, int arg1)
{
    cri_error_set_callback(arg0, arg1);
}
