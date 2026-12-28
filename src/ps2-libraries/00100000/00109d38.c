/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_003bb230[];
extern int D_00349948;
extern void kernel_copy_exec_args(void *, int, int);
extern void kernel_prepare_exec(void);
extern void _ExecOSD(int, int);

void ExecOSD(int arg0, int arg1)
{
    int value4;

    kernel_copy_exec_args(D_003bb230, arg0, arg1);
    kernel_prepare_exec();
    value4 = D_00349948;
    _ExecOSD(arg0, (value4 + 4));
}
