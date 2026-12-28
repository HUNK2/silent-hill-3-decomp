/* Diagnostic hook globals and the legacy argument cursor are provisional. */
extern char D_0037aa50[];
extern void (*D_0037aa48)(void *, const char *);
extern void *D_0037aa4c;
extern int vsprintf(char *, const char *, void *);

void lsc_report_error(const char *format, ...)
{
    /* The EE ABI saves the seven unnamed integer slots before the stack arguments. */
    char *arguments = (char *)__builtin_next_arg(format) - 7 * sizeof(long long);
    vsprintf(D_0037aa50, format, arguments);
    if (D_0037aa48 != 0)
        D_0037aa48(D_0037aa4c, D_0037aa50);
}
