typedef struct Channel Channel;
typedef struct {
    unsigned char unknown[0x20];
    void (*complete)(Channel *, int, int *);
} ChannelOps;
struct Channel { const ChannelOps *ops; };

typedef struct {
    signed char reserved, busy, active, spare;
    Channel *input, *output;
    int inputLength, processed, outputLength, pending, fields[4];
    int request;
    int unknown[3];
    int total;
} Transfer;

extern int sceSifDmaStat(int);

void dtr_stop(Transfer *transfer)
{
    int total, processed;
    volatile Transfer *state = transfer;
    transfer->busy = 0;
    if (transfer->active == 1) {
        while (sceSifDmaStat(transfer->request) >= 0) {
        }
        transfer->input->ops->complete(transfer->input, 0, &transfer->inputLength);
        transfer->inputLength = 0;
        transfer->processed = 0;
        transfer->output->ops->complete(transfer->output, 1, &transfer->outputLength);
        transfer->outputLength = 0;
        total = state->total;
        processed = state->processed;
        state->active = 0;
        total += processed;
        state->pending = 0;
        transfer->total = total;
    }
}





