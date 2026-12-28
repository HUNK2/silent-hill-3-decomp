/* Field types and callback signatures are inferred from register use. */
extern int D_00349948;
extern int kernel_copy_exec_args(int, int, int);
extern void kernel_prepare_exec(void);
extern void _LoadExecPS2(int, int, int);

void LoadExecPS2(int arg0, int arg1, int arg2)
{
    int result0;
    int value4;

    result0 = kernel_copy_exec_args(arg0, arg1, arg2);
    kernel_prepare_exec();
    value4 = D_00349948;
    _LoadExecPS2(result0, arg1, (value4 + 4));
}
