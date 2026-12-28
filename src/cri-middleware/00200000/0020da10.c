typedef struct Device Device;
typedef struct {
    void (*reserved[8])(void);
    void (*write)(Device *, int, const void *);
} DeviceOps;
struct Device { const DeviceOps *ops; };
typedef struct { int reserved; Device *device; } Channel;
typedef struct {
    signed char status, index;
    unsigned short flags;
    Channel *channel;
    unsigned char payload[8];
} Record;
/* A 16-byte header holding the record count precedes the records. */
typedef struct {
    int count;
    int reserved[3];
    Record records[1];
} Packet;

extern void FUN_0020bd40(void), FUN_0020bd80(void);

void FUN_0020da10(void *unused, Packet *packet)
{
    int i, count;
    Record *record;

    if (packet == 0) {
        for (;;) {
        }
    }
    count = packet->count;
    FUN_0020bd40();
    for (i = 0; i < count; i++) {
        record = &packet->records[i];
        if (record->status == 0)
            record->channel->device->ops->write(record->channel->device, record->index, record->payload);
    }
    FUN_0020bd80();
}
