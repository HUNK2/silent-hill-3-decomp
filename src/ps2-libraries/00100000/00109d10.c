/* Field types and callback signatures are inferred from register use. */
extern void kernel_prepare_exec(void);
extern void _Exit(int);

void Exit(int arg0)
{
    kernel_prepare_exec();
    _Exit(arg0);
}
