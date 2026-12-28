/* Field types and callback signatures are inferred from register use. */
extern int D_0034c978;
extern void _puts_r(int, int);

void puts(int arg0)
{
    int value0;

    value0 = D_0034c978;
    _puts_r(value0, arg0);
}
