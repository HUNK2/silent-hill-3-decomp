/* Field types and callback signatures are inferred from register use. */
extern int D_0034c978;
extern int _strtol_r(int, int, int, int);

int strtol(int arg0, int arg1, int arg2)
{
    int value0;

    value0 = D_0034c978;
    return _strtol_r(value0, arg0, arg1, arg2);
}
