/* Field types and callback signatures are inferred from register use. */
extern int D_0034c978;
extern int _localeconv_r(int);

int localeconv(void)
{
    int value0;

    value0 = D_0034c978;
    return _localeconv_r(value0);
}
