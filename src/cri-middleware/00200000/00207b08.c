/* Request fields and completion states are provisional. */
typedef struct Operation Operation;
typedef struct {
    signed char active, device, state;
    unsigned char reserved[5];
    unsigned long long byteCount;
    int sectors, error, command, position;
    unsigned char *destination;
    int length, pending;
    Operation *operation;
} Request;

extern const char D_003c3000[], D_003c3018[], D_003c3038[];
extern int D_0037a900;
extern void htci_call_error_callback(Request *, const char *);
extern int htci_is_any_reading(void);
extern Operation *srd_create(void);
extern int srd_req_rd_host(Operation *, int, long long, long long, unsigned char *);
extern void htci_clear_read_tail(Request *);
extern void SRD_WaitForExecServer(void), srd_exec_server(void), SRD_Destroy(Operation *);

int htCiReqRd(Request *request, int sectors, unsigned char *output)
{
    int remaining;
    unsigned long long extent;

    if (request == 0) {
        htci_call_error_callback(request, D_003c3000);
        return 0;
    }
    if (sectors < 0) {
        htci_call_error_callback(request, D_003c3018);
        return 0;
    }
    if (output == 0) {
        htci_call_error_callback(request, D_003c3038);
        return 0;
    }
    if (htci_is_any_reading() == 1) {
        return 0;
    }
    if (request->state == 2) {
        return 0;
    }
    if (sectors == 0) {
        request->state = 1;
        return 0;
    }
    request->operation = srd_create();
    if (request->operation == 0) {
        return 0;
    }
    request->destination = output;
    remaining = request->sectors - request->position;
    request->length = sectors < remaining ? sectors : remaining;
    extent = sectors * 2048;
    if (request->byteCount < extent) {
        extent = request->byteCount;
    }
    htci_clear_read_tail(request);
    if (srd_req_rd_host(request->operation, request->command, request->position, extent, output) == 0) {
        return 0;
    }
    if (D_0037a900 == 1) {
        SRD_WaitForExecServer();
        srd_exec_server();
        request->position += request->length;
        SRD_Destroy(request->operation);
        request->operation = 0;
        request->state = 1;
        request->pending = request->length;
    } else {
        request->state = 2;
        request->pending = 0;
    }
    request->error = 0;
    return request->length;
}
