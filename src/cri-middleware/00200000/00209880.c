/* Field types and callback signatures are inferred from register use. */
extern int D_0037aa48;
extern int D_0037aa4c;

void lsc_set_error_callback(int arg0, int arg1)
{
    if (arg0 == 0) {
        D_0037aa48 = 0;
        D_0037aa4c = 0;
        return;
    }
    D_0037aa48 = arg0;
    D_0037aa4c = arg1;
}
