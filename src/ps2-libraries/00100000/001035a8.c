/* Interpret the original completion codes, then signal any waiting client. */
typedef struct {
    int handle, unknown, semaphore;
    unsigned char reserved[8];
    int transferred, fault;
    void (*callback)(void *);
    void *context;
    int result;
} Transfer;
typedef struct {
    unsigned char data[0x1c];
    Transfer *transfer;
    unsigned command;
    int result, transferred, fault;
} Reply;
extern int iSignalSema(int);
extern void sif_rpc_free_packet(int);

void sif_rpc_on_request_end(Reply *reply)
{
    Transfer *transfer;
    switch (reply->command) {
    case 0x8000000a:
        transfer = reply->transfer;
        if (!transfer->callback)
            goto signal;
        transfer->callback(transfer->context);
        break;
    case 0x80000009:
        transfer = reply->transfer;
        transfer->result = reply->result;
        transfer->transferred = reply->transferred;
        transfer->fault = reply->fault;
        goto signal;
    case 0x8000000b:
    default:
        break;
    }
    transfer = reply->transfer;
signal:
    if (transfer->semaphore >= 0)
        iSignalSema(transfer->semaphore);
    sif_rpc_free_packet(transfer->handle);
    transfer->handle = 0;
}

