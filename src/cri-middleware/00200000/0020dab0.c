/* Callback input and result packet fields are provisional. */
typedef struct { unsigned char bytes[8]; } Payload;
typedef union {
    Payload payload;
    int words[2];
} Result;
typedef struct Object Object;
typedef struct {
    void (*reserved[6])(void);
    void (*read)(Object *, int, int, Result *);
} Methods;
struct Object { const Methods *methods; };

typedef struct {
    signed char active;
    unsigned char tag;
    unsigned short flags;
    Object *object;
    int reserved, channel, handle;
} Slot;

typedef struct {
    signed char state;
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

extern Slot D_00386ed0[32];
extern void FUN_0020bd40(void), FUN_0020bd80(void);

void FUN_0020dab0(int unused, Batch *batch)
{
    int count = 0;
    int index;
    int active = 1;
    Record *records = batch->records;
    Slot *slot;

    FUN_0020bd40();
    index = 0;
    slot = D_00386ed0;
    do {
        if (slot->active == active) {
            unsigned int offset = (unsigned int)count * sizeof(Record);
            Record *record = (Record *)(offset + (unsigned int)records);
            for (;;) {
                Result result;
                int handle;
                unsigned char channel;
                unsigned short flags;
                if (count == sizeof(batch->records) / sizeof(*record))
                    goto finished;
                slot->object->methods->read(slot->object, slot->channel, 0x7fffffff, &result);
                if (result.words[1] == 0)
                    break;
                record->state = 0;
                ++count;
                channel = (unsigned char)slot->channel;
                handle = slot->handle;
                record->channel = channel;
                record->handle = handle;
                flags = slot->flags;
                __builtin_memcpy(&record->payload, &result.payload, sizeof(record->payload));
                record->flags = flags;
                ++record;
            }
        }
        ++index;
        ++slot;
    } while (index < 32);
finished:
    FUN_0020bd80();
    batch->count = count;
}


