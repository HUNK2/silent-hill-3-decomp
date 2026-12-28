extern int kernel_format_print(void *,void *);
int kprintf(void *p, ...) { void *ap=(char *)__builtin_next_arg(p)-56; return kernel_format_print(p,ap); }
