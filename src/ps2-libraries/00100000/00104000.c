typedef struct {
    unsigned unknown;
    void *(*handler)(unsigned, void *, int);
    void *input;
    int input_size;
    unsigned reserved[3];
    void *client;
    void *completion;
    unsigned command;
    void *output;
    int output_size;
    int notify;
    unsigned flags;
} Request;

typedef struct {
    unsigned reserved[4];
    unsigned transfer_state, unknown, id;
    void *client;
    unsigned command;
} Slot;

typedef struct {
    unsigned source, destination; /* DMA addresses held as integers. */
    unsigned bytes, flags;
} Transfer;

extern char D_003cb380[];
extern int sceSifWriteBackDCache(void *, int);
extern int DIntr(void), EIntr(void);
extern Slot *sif_rpc_get_reply_packet(void *, unsigned), *sif_rpc_next_ring_packet(void *);
extern int sceSifSendCmd(unsigned, void *, unsigned, void *, void *, int);
extern int sceSifSetDma(Transfer *, int);

void sceSifExecRequest(Request *request)
{
    Transfer transfers[2];
    int result_size = 0;
    int count, sent;
    void *result = request->handler(request->command, request->input, request->input_size);
    Slot *reply;

    if (result)
        result_size = request->output_size;
    if (request->input_size > 0)
        sceSifWriteBackDCache(request->input, request->input_size);
    if (result_size > 0)
        sceSifWriteBackDCache(result, result_size);
    DIntr();
    if (request->flags & 4)
        reply = sif_rpc_get_reply_packet(D_003cb380, request->flags >> 16);
    else
        reply = sif_rpc_next_ring_packet(D_003cb380);
    EIntr();

    reply->command = 0x8000000au;
    reply->client = request->client;
    if (request->notify) {
        while (!sceSifSendCmd(0x80000008u, reply, 0x40, result, request->output, result_size)) {
        }
        return;
    }

    reply->id = 0;
    reply->transfer_state = 0;
    count = 0;
    if (result_size > 0) {
        transfers[0].source = (unsigned)result;
        transfers[0].destination = (unsigned)request->output;
        transfers[0].bytes = result_size;
        transfers[0].flags = 0;
        count = 1;
    }
    transfers[count].source = (unsigned)reply;
    transfers[count].destination = (unsigned)request->completion;
    transfers[count].bytes = 0x40;
    transfers[count].flags = 0;
    ++count;
    do {
        sent = sceSifSetDma(transfers, count);
        if (!sent) {
            int delay;
            for (delay = 0x100000; delay--; ) {
            }
        }
    } while (!sent);
}


