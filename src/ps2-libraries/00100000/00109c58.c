/* Log the event, call the hook and forward it with the current state record. */
extern const char D_003bb230[];
extern unsigned char *D_00349948;
extern void kernel_copy_exec_args(const char *, int, int);
extern void kernel_prepare_exec(void);
extern int _ExecPS2(int, int, int, void *);

long long ExecPS2(int first, int second, int third, int detail)
{
    kernel_copy_exec_args(D_003bb230, third, detail);
    kernel_prepare_exec();
    return _ExecPS2(first, second, third, D_00349948 + 4);
}



