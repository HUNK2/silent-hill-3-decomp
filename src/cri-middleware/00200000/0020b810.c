/* The command batch coordinates a group of input channels. Field names are provisional. */
typedef struct Device Device;
typedef union {
    unsigned char bytes[8];
    int words[2];
} Packet;
typedef struct {
    void (*reserved[6])(void);
    void (*read)(Device *, int, int, Packet *);
    void (*unused)(void);
    void (*write)(Device *, int, const Packet *);
    int (*position)(Device *, int);
} DeviceOps;
struct Device { const DeviceOps *ops; };
typedef struct {
    int reserved[2];
    Device *device;
} Channel;
typedef struct Transfer Transfer;
typedef union { Channel *channel; Transfer *transfer; } Entry;
typedef struct {
    unsigned char reserved[8];
    Entry entries[4];
    unsigned char other[14];
    signed char count;
    unsigned char attributes[33];
    signed char active;
    unsigned char reserved2[2];
    unsigned char pending;
    unsigned char reserved3[8];
    int position;
} Group;

extern int FUN_00204b08(Transfer *);
extern void FUN_00204d08(Transfer *);

void FUN_0020b810(Group *group)
{
    int ready, index, active, channelCount;
    Packet packet;
    Entry *channel;
    Entry *transfer;
    Device *device;
    unsigned char count;

    if (group->active != 1)
        return;
    ready = 0;
    channelCount = group->count;
    count = *(unsigned char *)&group->count;
    index = 0;
    if (channelCount > 0) {
        active = 1;
        channel = group->entries;
        do {
            if (FUN_00204b08(channel[2].transfer) != active) {
                device = channel->channel->device;
                if (device->ops->position(device, 0) == group->position)
                    ++ready;
            }
            ++index;
            ++channel;
            channelCount = group->count;
            count = *(unsigned char *)&group->count;
        } while (index < channelCount);
    }
    if (ready != (signed char)count)
        return;
    index = 0;
    if (index >= ready)
        return;
    transfer = group->entries + 2;
    channel = group->entries;
    do {
        device = channel->channel->device;
        device->ops->read(device, 0, 0x7fffffff, &packet);
        {
            Channel *current = channel->channel;
            Device *writer = current->device;
            writer->ops->write(writer, 0, &packet);
        }
        device = channel->channel->device;
        device->ops->read(device, 0, 0x7fffffff, &packet);
        if (packet.words[1] != group->position) {
            for (;;) {
            }
        }
        device = channel->channel->device;
        ++channel;
        ++index;
        device->ops->write(device, 0, &packet);
        group->pending = 0;
        FUN_00204d08((transfer++)->transfer);
    } while (index < group->count);
}






