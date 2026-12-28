/* Wait for the device to report a sufficient count. Use the default timeout when no override is supplied. */
typedef struct {
    unsigned int opaque[4];
    volatile unsigned int count;
} Device;

extern const char D_003bba28[];
extern void kernel_tty_printf(const char *, ...);
extern void sceDmaPause(Device *);

void dma_wait_address(Device *device, unsigned int required, int override)
{
    int timeout = override ? override : 0x1000000;
    while (device->count < required) {
        if (--timeout < 0) {
            kernel_tty_printf(D_003bba28);
            sceDmaPause(device);
        }
    }
}
