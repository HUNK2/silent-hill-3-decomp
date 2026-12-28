/* Shared execution-server flags and mode dispatch. */
typedef struct {
    unsigned char reserved;
    signed char mode;
} Request;

extern Request D_003785f8;
extern volatile int D_00378634, D_00378638, D_0037863c;
extern void svm_lock(void);
extern void svm_unlock(void);
extern void srd_exec_dvd(Request *);
extern void srd_exec_host(Request *);

void srd_exec_server(void)
{
    Request *request = &D_003785f8;
    int busy = 1;
    int mode;
    svm_lock();
    if (D_00378634 == busy) {
        svm_unlock();
        return;
    }
    D_00378634 = busy;
    svm_unlock();

    mode = request->mode;
    if (mode == busy) {
        volatile int *lock = &D_00378638;
        if (*lock == mode)
            svm_lock();
        srd_exec_dvd(request);
        if (*lock == mode)
            svm_unlock();
    }

    if (request->mode == 2) {
        volatile int *lock = &D_0037863c;
        int secondBusy = 1;
        if (*lock == secondBusy)
            svm_lock();
        srd_exec_host(request);
        if (*lock == secondBusy)
            svm_unlock();
    }
    D_00378634 = 0;
}
