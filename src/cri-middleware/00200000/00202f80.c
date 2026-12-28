/* Field types and callback signatures are inferred from register use. */
extern int D_003785ec;
extern int D_003785f0;

void cvfs_set_error_callback(int arg0, int arg1)
{
    if (arg0 == 0) {
        D_003785ec = 0;
        D_003785f0 = 0;
        return;
    }
    D_003785ec = arg0;
    D_003785f0 = arg1;
}
