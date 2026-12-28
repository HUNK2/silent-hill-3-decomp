/* The request fields and completion states are provisional. */
typedef struct Operation Operation;
typedef struct {
    signed char active, device, state;
    unsigned char reserved[17];
    int pending;
    int unknown;
    Operation *operation;
} Request;

extern const char D_003c2b48[], D_003c2ba8[];
extern int D_0037a348;
extern void dvci_call_error_callback(Request *, const char *);
extern void SRD_Break(Operation *);
extern void srd_exec_server(void), dvci_exec_server(void), dvci_get_stat(Request *);
extern void debug_printf(const char *, ...);

void dvCiStopTr(Request *request)
{
    int count = 0;
    int busy, limit, state;
    if (request == 0) {
        dvci_call_error_callback(request, D_003c2b48);
        return;
    }
    if ((unsigned char)request->state < 2)
        return;
    if (request->operation != 0)
        SRD_Break(request->operation);

    busy = 2;
    limit = 0x9ffff;
    for (;;) {
        srd_exec_server();
        dvci_exec_server();
        dvci_get_stat(request);
        state = request->state;
        if (state != busy) {
            request->pending = 0;
            goto finished;
        }
        ++count;
        if (count > limit) {
            if (D_0037a348 == state) {
                request->pending = 0;
                goto finished;
            }
            debug_printf(D_003c2ba8);
            request->pending = 0;
            goto finished;
        }
    }
finished:
    request->state = 0;
}
