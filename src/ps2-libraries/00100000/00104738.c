/* Field types and callback signatures are inferred from register use. */
extern int D_003495ac;
extern void fileio_init_lock(void);
extern void WaitSema(int);

int fileio_lock(void)
{
    int value2;

    fileio_init_lock();
    value2 = D_003495ac;
    WaitSema(value2);
    return 0;
}
