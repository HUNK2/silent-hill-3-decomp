/* Request states, sector counters and mode fields are provisional. */
typedef struct Operation Operation;
typedef struct {
    unsigned char retries, speed, pattern;
} ReadMode;
typedef struct {
    signed char active, device, state, tag;
    unsigned int size;
    int sectors, position, length, pending;
    void *destination;
    Operation *operation;
    int firstSector;
    unsigned char reserved[32];
    ReadMode mode;
} Request;

extern const ReadMode D_0037a340;
extern const char D_003c2b48[], D_003c2b60[], D_003c2b80[];
extern int D_0037a344;
extern void dvci_call_error_callback(Request *, const char *);
extern Operation *srd_create(void);
extern int srd_req_rd_dvd(Operation *, int, int, void *, ReadMode *);
extern void InvalidDCache(void *, void *);
extern void SRD_WaitForExecServer(void), srd_exec_server(void);
extern void srd_wait_request(Operation *), SRD_Destroy(Operation *);

int dvCiReqRd(Request *request, int sectors, unsigned char *output)
{
    int busy;
    int status, length, remaining;
    int position, completed;
    const volatile ReadMode *mode;
    Operation *operation;
    if (request == 0) {
        dvci_call_error_callback(request, D_003c2b48);
        return 0;
    }
    if (sectors < 0) {
        dvci_call_error_callback(request, D_003c2b60);
        return 0;
    }
    if (output == 0) {
        dvci_call_error_callback(request, D_003c2b80);
        return 0;
    }
    busy = 2;
    if (request->state == busy)
        return 0;
    if (sectors == 0) {
        request->state = 1;
        return 0;
    }

    operation = srd_create();
    request->operation = operation;
    if (operation == 0)
        return 0;
    mode = &D_0037a340;
    request->mode.retries = mode->retries;
    request->mode.speed = mode->speed;
    request->mode.pattern = mode->pattern;
    remaining = request->sectors - request->position;
    length = sectors < remaining ? sectors : remaining;
    request->destination = output;
    request->length = length;
    InvalidDCache(output, output + (length << 11) - 1);
    if (!srd_req_rd_dvd(request->operation, request->firstSector + request->position,
                     request->length, request->destination, &request->mode))
        return 0;
    status = D_0037a344;
    if (status == 1) {
        SRD_WaitForExecServer();
        srd_exec_server();
        srd_wait_request(request->operation);
        SRD_Destroy(request->operation);
        request->operation = 0;
        position = request->position;
        completed = request->length;
        request->pending = sectors;
        position += completed;
        request->state = status;
        request->position = position;
    } else {
        request->state = busy;
        completed = request->length;
    }
    return completed;
}
