/* Initialize the request block and round its byte length to a block count. */
typedef struct {
    unsigned char ready, pending, reserved[2];
    int blockSize, byteLength, blocks;
    int field10, field14, field18;
    unsigned char payload[1];
} Request;

extern int mfci_get_file_size(void *);

void mfci_init_handle(Request *request)
{
    int bytes, blockSize, blocks;
    request->blockSize = 2048;
    bytes = mfci_get_file_size(request->payload);
    request->byteLength = bytes;
    blockSize = request->blockSize;
    blocks = (bytes + blockSize - 1) / blockSize;
    request->ready = 1;
    request->field14 = request->field18 = request->field10 = 0;
    request->pending = 0;
    request->blocks = blocks;
}

