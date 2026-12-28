/* The diagnostics identify a server type and function id; table extent is provisional. */
typedef int (*Callback)(void *);
typedef struct {
    Callback callback;
    void *context;
} Hook;

extern Hook D_01f207e0[];
extern const char D_003c3e18[], D_003c3e40[], D_003c3e68[];
extern void svm_report_error(const char *);
extern void svm_lock(void), svm_unlock(void);

void SVM_SetCbSvrId(int type, int id, Callback callback, void *context)
{
    Hook *hook;
    if ((unsigned int)id >= 4)
        svm_report_error(D_003c3e18);
    if (type < 0 || id >= 7)
        svm_report_error(D_003c3e40);

    svm_lock();
    hook = &D_01f207e0[type * 4 + id];
    if (hook->callback != 0)
        svm_report_error(D_003c3e68);
    hook->callback = callback;
    hook->context = context;
    svm_unlock();
}
