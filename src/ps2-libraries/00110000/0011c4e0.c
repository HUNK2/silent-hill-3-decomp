typedef struct {
    int operation;
    long long first;
    long long second;
} Request;
typedef struct CallbackOwner CallbackOwner;
typedef struct {
    unsigned char reserved[0x858];
    CallbackOwner *callback_owner;
} Device;
extern int DIntr(void);
extern void EIntr(void);
extern void mpeg_ipu_send_command(Device *, unsigned);
extern int mpeg_dispatch_callback(CallbackOwner *, Request *);

/* Schedule a DMA transfer, notify the receiver, and wait for completion. */
void mpeg_convert_blocks_to_rgb(Device *device, unsigned address, unsigned blocks)
{
    Request request;
    unsigned count = blocks * 64;
    int interrupts;
    while (*(volatile int *)0x10002010 < 0) {
    }
    interrupts = DIntr();
    *(volatile unsigned *)0x1000b010 = address & 0x0fffffffu;
    *(volatile unsigned *)0x1000b020 = count;
    *(volatile unsigned *)0x1000b000 = 0x100;
    if (interrupts)
        EIntr();

    mpeg_ipu_send_command(device, blocks | 0x70000000u);
    request.operation = 4;
    mpeg_dispatch_callback(device->callback_owner, &request);
    while ((*(volatile unsigned *)0x1000b000 >> 8) & 1) {
    }
    while (*(volatile int *)0x10002010 < 0) {
    }
}
