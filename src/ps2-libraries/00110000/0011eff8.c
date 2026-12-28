/* Clears the decoder command register, starts a four-quadword input DMA, then issues a command.
   Notification tags 2 and 3 bracket the work. Their meaning is inferred. */
typedef struct Owner Owner;
typedef struct {
    unsigned char reserved[0x858];
    Owner *owner;
} Device;

extern int mpeg_dispatch_callback(Owner *, int *);
extern void mpeg_ipu_wait_idle(Device *);
extern void mpeg_ipu_send_command(Device *, unsigned);
extern int DIntr(void);
extern void EIntr(void);

void mpeg_load_default_quant_matrix(Device *device, unsigned command, unsigned address)
{
    int request[8];
    int interrupt_state;
    request[0] = 2;
    mpeg_dispatch_callback(device->owner, request);
    mpeg_ipu_wait_idle(device);
    *(volatile unsigned *)0x10002000 = 0;
    mpeg_ipu_wait_idle(device);
    interrupt_state = DIntr();
    address &= 0xfffffff;
    *(volatile unsigned *)0x1000b410 = address;
    *(volatile unsigned *)0x1000b420 = 4;
    *(volatile unsigned *)0x1000b400 = 0x101;
    if (interrupt_state)
        EIntr();
    mpeg_ipu_send_command(device, command);
    mpeg_ipu_wait_idle(device);
    request[0] = 3;
    mpeg_dispatch_callback(device->owner, request);
}
