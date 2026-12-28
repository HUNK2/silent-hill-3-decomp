/* Poll the device status and record a failed control request. */
typedef struct {
    unsigned char reserved0[2];
    unsigned char state;
    unsigned char reserved1[0x2d];
    int handle;
    int error;
} Request;

extern volatile int D_0037863c;
extern const char D_003c2510[];
extern void svm_lock(void);
extern void svm_unlock(void);
extern void srd_set_trace_code(int);
extern int sceIoctl(int, int, void *);
extern void srd_delay(void);
extern int debug_printf(const char *, ...);

void srd_wait_hst(Request *request)
{
    int retries = 0;
    int status = 1;
    int result;

    for (;;) {
        if (status != 1) {
            return;
        }
        if (D_0037863c == 1) {
            svm_lock();
            srd_set_trace_code(1100);
            result = sceIoctl(request->handle, 1, &status);
            srd_set_trace_code(1101);
            svm_unlock();
        } else {
            srd_set_trace_code(1100);
            result = sceIoctl(request->handle, 1, &status);
            srd_set_trace_code(1101);
        }
        if (result < 0) {
            request->state = 9;
            request->error = result;
            break;
        }
        srd_delay();
        if (++retries > 0x6000) {
            debug_printf(D_003c2510);
            return;
        }
    }
}
