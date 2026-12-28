/* The request fields and completion states are provisional. */
typedef struct Operation Operation;
typedef struct {
    signed char active, device, state;
    unsigned char reserved[37];
    int pending;
    Operation *operation;
} Request;

extern const char D_003c3060[], D_003c3078[];
extern int D_0037a904;
extern void htci_call_error_callback(Request *, const char *);
extern void SRD_Break(Operation *), htci_delay(void);
extern void srd_exec_server(void), htci_exec_server(void), htci_get_stat(Request *);
extern void debug_printf(const char *, ...);

void htCiStopTr(Request *request)
{
    int count = 0;

    if (request == 0) {
        htci_call_error_callback(request, D_003c3060);
        return;
    }
    if ((unsigned char)request->state < 2)
        return;
    if (request->operation != 0)
        SRD_Break(request->operation);

    for (;;) {
        srd_exec_server();
        htci_exec_server();
        htci_get_stat(request);
        if (request->state != 2)
            break;
        if (++count > 0x63fff6) {
            if (D_0037a904 != request->state)
                debug_printf(D_003c3078);
            break;
        }
        htci_delay();
    }
    request->state = 0;
    request->pending = 0;
}
