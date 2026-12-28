/* Callback context type is provisional. */
typedef struct {
    void (*callback)(void *, const char *);
    void *context;
} Hook;

extern Hook D_01f20908;
extern char D_00387a70[256];
extern void *memset(void *, int, unsigned int);
extern int vsprintf(char *, const char *, void *);

void svm_report_error_format(const char *format, ...)
{
    char *arguments;
    memset(D_00387a70, 0, sizeof(D_00387a70));
    /* The EE ABI saves the seven unnamed integer slots before stack arguments. */
    arguments = (char *)__builtin_next_arg(format) - 7 * sizeof(long long);
    vsprintf(D_00387a70, format, arguments);
    if (D_01f20908.callback != 0)
        D_01f20908.callback(D_01f20908.context, D_00387a70);
}
