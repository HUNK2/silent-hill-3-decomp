/* Transfer state, callback arguments and DMA descriptor layout are provisional. */
typedef struct {
    unsigned char reserved[60];
    int sequence;
} Peer;
typedef void Callback(void *, unsigned char *, int);
typedef struct {
    unsigned int source;
    void *destination;
    int length;
    int flags;
} Dma;

typedef struct {
    union {
        unsigned int word;
        struct { signed char active, state, pending, reserved; } bytes;
    } status;
    int handle, sequence;
    unsigned char *buffer;
    int length;
    Peer *peer;
    void *destination;
    int transferSize;
    Callback *complete;
    void *completeContext;
    Callback *produce;
    void *produceContext;
    Dma dma;
    int dmaId;
} Transfer;

extern int D_00378e88, D_00378e7c;
extern void SyncDCache(void *, void *), InvalidDCache(void *, void *);
extern int sceSifSetDma(Dma *, int);

void dtx_exec_object(Transfer *transfer)
{
    int sequence;
    ++D_00378e88;
    if (transfer->status.bytes.state == 1 && transfer->sequence < transfer->peer->sequence) {
        int length = transfer->length;
        unsigned char *buffer = transfer->buffer;
        Callback *complete;
        int completedSequence;
        InvalidDCache(buffer, buffer + length - 1);
        complete = transfer->complete;
        complete(transfer->completeContext, transfer->buffer, transfer->length);
        completedSequence = transfer->peer->sequence;
        transfer->status.bytes.state = 0;
        transfer->sequence = completedSequence;
    }
    if ((transfer->status.word & 0x00ffff00) != 0x00010000)
        return;
    if (D_00378e7c != 1)
        return;
    transfer->produce(transfer->produceContext, transfer->buffer, transfer->length);
    sequence = transfer->sequence + 1;
    transfer->sequence = sequence;
    transfer->peer->sequence = sequence;
    SyncDCache(transfer->buffer, transfer->buffer + transfer->length - 1);
    InvalidDCache(transfer->buffer, transfer->buffer + transfer->length + 63);
    transfer->dma.source = (unsigned int)transfer->buffer & 0x0fffffff;
    transfer->dma.destination = transfer->destination;
    transfer->dma.length = transfer->transferSize;
    transfer->dma.flags = 0;
    transfer->dmaId = sceSifSetDma(&transfer->dma, 1);
    transfer->status.bytes.state = 1;
}
