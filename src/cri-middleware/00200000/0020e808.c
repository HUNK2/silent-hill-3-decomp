/* The diagnostics identify a server type and function id; table extent is provisional. */
typedef struct {
    int (*callback)(void *);
    void *context;
} Hook;

extern Hook D_01f207e0[];
extern const char D_003c3ea0[], D_003c3ec8[];
extern void svm_report_error(const char *);

int SVM_ExecSvrFuncId(int type, int id)
{
    Hook *hook;
    int result = 0;
    if ((unsigned int)id >= 4)
        svm_report_error(D_003c3ea0);
    if (type < 0 || id >= 7)
        svm_report_error(D_003c3ec8);

    hook = &D_01f207e0[type * 4 + id];
    if (hook->callback != 0)
        result = hook->callback(hook->context);
    return result;
}
