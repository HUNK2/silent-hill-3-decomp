extern char *D_00349948;
extern int D_0034a400[];
extern void kernel_exec_args_set_syscall(int, int);
extern int kernel_exec_args_copy(void *, const void *, unsigned);
extern unsigned strlen(const char *);

char *kernel_copy_exec_args(const char *text, int count, const char **args)
{
    char *header = D_00349948;
    char *cursor = header + 64;
    char *base = cursor;
    unsigned length;

    kernel_exec_args_set_syscall(D_0034a400[0], D_0034a400[1]);
    if (count > 15)
        count = 15;
    kernel_exec_args_copy(header, &cursor, sizeof(cursor));
    header += 4;
    length = strlen(text) + 1;
    kernel_exec_args_copy(cursor, text, length);
    cursor += length;

    if (count > 0) {
        const char **p = args;
        do {
            kernel_exec_args_copy(header, &cursor, sizeof(cursor));
            header += 4;
            --count;
            length = strlen(*p) + 1;
            kernel_exec_args_copy(cursor, *p, length);
            p++;
            cursor += length;
        } while (count);
    }
    return base;
}

