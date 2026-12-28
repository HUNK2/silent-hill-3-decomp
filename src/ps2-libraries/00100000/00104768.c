/* Field types and callback signatures are inferred from register use. */
extern int D_003495ac;
extern void SignalSema(int);

void fileio_unlock(void)
{
    int value0;

    value0 = D_003495ac;
    SignalSema(value0);
}
