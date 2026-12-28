typedef struct {
    volatile int completed;
    int error;
    int size;
    unsigned address;
    int expected;
} TransferState;

typedef struct {
    unsigned char reserved[0x858];
    struct Owner *owner;
} Device;

typedef struct {
    int operation;
    unsigned char reserved[28];
    TransferState state;
} Request;

extern void mpeg_on_csc_output_dma_end(void);
extern int AddDmacHandler2(int, void (*)(void), int, TransferState *);
extern void RemoveDmacHandler(int, int);
extern int EnableDmac(int);
extern void DisableDmac(int);
extern int DIntr(void);
extern void EIntr(void);
extern int mpeg_dispatch_callback(struct Owner *, int *);
extern const char D_003bbf68[];
extern void mpeg_report_error(Device *, const char *);

/* Start a DMA transfer in fixed size pieces, with the callback queueing the rest,
   then wait for the decoder to finish. Sibling of 0011c4e0. */
void mpeg_convert_large_picture_to_rgb(Device *device, unsigned address, int size)
{
    Request request;
    int chunk = 1023; /* macroblocks sent per transfer; 0x3ff in the decoder command */
    int blocks = size / chunk + 1;
    int id;
    int state;

    request.state.size = size;
    request.state.address = (address + 0xffc00) & 0xfffffff;
    request.state.error = 0;
    request.state.completed = 0;
    request.state.expected = blocks;
    while (*(volatile int *)0x10002010 < 0) {
    }
    id = AddDmacHandler2(3, mpeg_on_csc_output_dma_end, 0, &request.state);
    *(volatile unsigned *)0x1000e010 = 8;
    EnableDmac(3);
    state = DIntr();
    *(volatile unsigned *)0x1000b010 = address & 0xfffffff;
    *(volatile unsigned *)0x1000b020 = chunk * 64;
    *(volatile unsigned *)0x1000b000 = 0x100;
    if (state)
        EIntr();
    *(volatile unsigned *)0x10002000 = chunk | 0x70000000u;
    request.operation = 4;
    mpeg_dispatch_callback(device->owner, &request.operation);
    {
        int error = request.state.error;
        int expected = request.state.expected;

        while (request.state.completed < expected) {
        }
        if (error)
            mpeg_report_error(device, D_003bbf68);
    }
    while (*(volatile int *)0x10002010 < 0) {
    }
    DisableDmac(3);
    RemoveDmacHandler(3, id);
}
