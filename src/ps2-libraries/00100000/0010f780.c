/* Field types and callback signatures are inferred from register use. */
extern int D_0034c978;
extern void _setlocale_r(int, int, int);

void setlocale(int arg0, int arg1)
{
    int value0;

    value0 = D_0034c978;
    _setlocale_r(value0, arg0, arg1);
}
