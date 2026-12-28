/* Request fields and device state values are inferred from the SRD routines. */
typedef struct { unsigned char bytes[4]; } Options;
typedef struct {
    signed char active, device, state, unused;
    int count;
    int command, first, second;
    Options options;
} Descriptor;

extern const char D_003c24e0[];
extern void debug_printf(const char *, ...), srd_set_trace_code(int);
extern int sceCdSync(int);
extern void svm_lock(void), svm_unlock(void);

int srd_req_rd_dvd(Descriptor *descriptor, int command, int first, int second, const Options *options)
{
    int ready, state, active, idle;
    int accepted = 0;
    srd_set_trace_code(0x4b0);
    ready = sceCdSync(1);
    srd_set_trace_code(0x4b1);
    if (ready == 1) {
        debug_printf(D_003c24e0);
        return 0;
    }
    svm_lock();
    active = 1;
    state = descriptor->state;
    idle = 3;
    if (state == 0 || state == idle || state == 9) {
        volatile Descriptor *request = descriptor;
        request->state = active;
        accepted = 1;
        request->device = active;
        request->command = command;
        descriptor->options = *options;
        request->first = first;
        request->second = second;
        request->count = 0;
    }
    svm_unlock();
    return accepted;
}
