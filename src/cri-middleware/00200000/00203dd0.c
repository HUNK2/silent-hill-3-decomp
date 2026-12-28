/* SRD request fields and status values are provisional. */
typedef struct {
    signed char active, device, state;
    unsigned char reserved[49];
    int error;
} Request;

extern volatile int D_00378644, D_00378640, D_0037864c;
extern const char D_003c2568[];
extern void svm_lock(void), svm_unlock(void), srd_set_trace_code(int);
extern int sceCdGetError(void);
extern void debug_printf(const char *, ...);

int srd_check_drive_error(Request *request)
{
    int status;
    int active;
    if (D_00378644 == 0)
        return 0;
    if (request->state != 2)
        return 0;

    active = 1;
    D_0037864c = active;
    if (D_00378640 == active) {
        svm_lock();
        srd_set_trace_code(0x578);
        status = sceCdGetError();
        srd_set_trace_code(0x579);
        svm_unlock();
    } else {
        srd_set_trace_code(0x5dc);
        status = sceCdGetError();
        srd_set_trace_code(0x5dd);
    }
    D_0037864c = 0;
    if (status != -1 && status != 0) {
        request->error = status;
        debug_printf(D_003c2568, status);
        return 1;
    }
    return 0;
}
