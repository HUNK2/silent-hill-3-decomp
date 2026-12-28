/* The batch begins with one header slot followed by callback records. */
typedef struct Device Device;
typedef struct {
    void (*reserved[8])(void);
    void (*write)(Device *, int, const void *);
} DeviceOps;
struct Device { const DeviceOps *ops; };
typedef struct { int reserved; Device *device; } Channel;
typedef union {
    int count;
    struct {
        signed char status, index;
        unsigned short flags;
        Channel *channel;
        unsigned char payload[8];
    } record;
} PacketSlot;

extern void FUN_0020bd40(void), FUN_0020bd80(void);

void FUN_0020dbc0(void *unused, PacketSlot *slot)
{
    int count;
    if (slot == 0) {
        for (;;) {
        }
    }
    count = slot->count;
    FUN_0020bd40();
    if (count > 0) {
        do {
            if (slot[1].record.status == 0) {
                Device *device = slot[1].record.channel->device;
                device->ops->write(device, 1, slot[1].record.payload);
            }
            ++slot;
        } while (--count != 0);
    }
    return FUN_0020bd80();
}





