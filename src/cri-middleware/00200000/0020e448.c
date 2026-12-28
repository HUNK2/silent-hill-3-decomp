typedef struct {
    void (*fn)(int);
    int arg;
} LockHook;

extern LockHook D_01f208f8, D_01f20900;

/* SH3_CONTEXT 0x0020e0d8 */
void svm_lock(void)
{
    if (D_01f208f8.fn)
        D_01f208f8.fn(D_01f208f8.arg);
}

/* SH3_CONTEXT 0x0020e108 */
void svm_unlock(void)
{
    if (D_01f20900.fn)
        D_01f20900.fn(D_01f20900.arg);
}

/* Callback context type and shared buffer capacity are provisional. */
typedef struct {
    void (*callback)(void *, const char *);
    void *context;
} ErrorHook;

extern ErrorHook D_01f20908;
extern char D_00387a70[];
extern char *strncpy(char *, const char *, unsigned int);

/* SH3_CONTEXT 0x0020e1e0 */
void svm_report_error(const char *message)
{
    strncpy(D_00387a70, message, 0xff);
    if (D_01f20908.callback != 0)
        D_01f20908.callback(D_01f20908.context, D_00387a70);
}

/* Four callback slots belong to each server type. */
typedef int (*Callback)(void *);
typedef struct {
    Callback callback;
    void *context;
} Hook;

extern Hook D_01f207e0[][4];
extern const char D_003c3dc8[];

int SVM_SetCbSvr(int type, Callback callback, void *context)
{
    int id;
    svm_lock();
    for (id = 0; id < 4; ++id) {
        Hook *hook = &D_01f207e0[type][id];
        if (hook->callback == 0) {
            hook->callback = callback;
            hook->context = context;
            break;
        }
    }
    if (id == 4)
        svm_report_error(D_003c3dc8);
    svm_unlock();
    return id == 4 ? -1 : id;
}
