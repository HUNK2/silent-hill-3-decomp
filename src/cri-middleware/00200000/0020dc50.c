/* The batch payload is copied as bytes and the callback result flag is provisional. */
typedef struct { unsigned char bytes[8]; } Payload;
typedef union { Payload payload; int words[2]; } ReadResult;

typedef struct Device Device;
typedef struct {
    void (*reserved[6])(void);
    void (*read)(Device *, int, int, ReadResult *);
} DeviceOps;
struct Device { const DeviceOps *ops; };

typedef struct {
    signed char active;
    unsigned char reservedByte;
    unsigned short flags;
    Device *device;
    int reservedWord;
    int channel;
    int handle;
} Channel;

typedef struct {
    unsigned char status;
    unsigned char channel;
    unsigned short flags;
    int handle;
    Payload payload;
} Record;

typedef struct {
    int count;
    int reserved[3];
    Record records[128];
} Batch;

extern Channel D_00386ed0[32];
extern void FUN_0020bd40(void);
extern void FUN_0020bd80(void);

void FUN_0020dc50(int unused, Batch *batch)
{
    int count = 0;
    int channelIndex;
    int active = 1;
    Record *records = batch->records;
    Channel *channel;

    FUN_0020bd40();
    channelIndex = 0;
    channel = D_00386ed0;
    do {
        if (channel->active == active) {
            unsigned int offset = (unsigned int)count * sizeof(Record);
            Record *record = (Record *)(offset + (unsigned int)records);
            for (;;) {
                ReadResult result;
                int handle;
                unsigned char id;
                unsigned short flags;
                if (count == sizeof(batch->records) / sizeof(*record))
                    goto finish;
                channel->device->ops->read(channel->device, channel->channel, 0x7fffffff, &result);
                if (!result.words[1])
                    break;
                record->status = 0;
                ++count;
                id = channel->channel;
                handle = channel->handle;
                record->channel = id;
                flags = channel->flags;
                record->handle = handle;
                __builtin_memcpy(&record->payload, &result.payload, sizeof(record->payload));
                record->flags = flags;
                ++record;
            }
        }
        ++channelIndex;
        ++channel;
    } while (channelIndex < 32);
finish:
    FUN_0020bd80();
    batch->count = count;
}
