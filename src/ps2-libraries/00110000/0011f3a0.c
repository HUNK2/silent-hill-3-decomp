typedef struct { unsigned char bytes[16]; } Payload;

typedef struct {
    unsigned flags;
    unsigned kind;
    unsigned width;
    unsigned height;
    Payload payload;
} Config;

typedef struct {
    unsigned flags;
    unsigned enabled;
    unsigned kind;
    unsigned width;
    unsigned height;
    Payload payload;
} Request;

typedef struct {
    int active;
    unsigned char reserved0[8];
    unsigned char *buffer;
    unsigned char reserved1[0x320];
} Slot;

typedef struct {
    unsigned char prefix[4];
    unsigned word;
    unsigned char reserved0[0x14];
    unsigned char entries[32];
    unsigned char reserved1[0x40];
    unsigned ready;
} Buffer;

extern Slot D_003cff40[];
extern int sceDbcCreateSocket(const Request *, Buffer *, Buffer *);
extern void *memset(void *, int, unsigned);

int scePad2CreateSocket(const Config *config, Buffer *buffer)
{
    Request request;
    int id;
    int enabled;
    Buffer *item;
    int remaining;

    if ((unsigned)buffer & 63)
        return -1;
    if (config) {
        request.flags = config->flags;
        request.kind = config->kind;
        request.width = config->width;
        request.height = config->height;
        __builtin_memcpy(&request.payload, &config->payload, sizeof(request.payload));
    } else {
        request.flags = 0;
        request.kind = 0;
        request.width = 0;
        request.height = 0;
        /* The default form leaves the bytes after the empty string untouched. */
        request.payload.bytes[0] = 0;
    }
    enabled = 1;
    request.enabled = enabled;
    request.flags |= 1;
    id = sceDbcCreateSocket(&request, buffer, buffer + 1);
    if (id < 0)
        return id;
    D_003cff40[id].active = enabled;
    D_003cff40[id].buffer = (unsigned char *)buffer;
    item = buffer;
    remaining = 1;
    do {
        item->prefix[0] = 0;
        item->ready = 0;
        item->prefix[1] = 0;
        item->prefix[3] = 0;
        --remaining;
        item->prefix[2] = 0;
        item->word = 0;
        memset(item->entries, 0xff, 32);
        ++item;
    } while (remaining >= 0);
    return id;
}


