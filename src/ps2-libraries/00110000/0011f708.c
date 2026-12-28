/* Control-field names and the initial request count are provisional. */
typedef union {
    unsigned low;
    struct {
        unsigned long long kind : 14;
        unsigned long long mode : 2;
        unsigned long long command : 8;
        unsigned long long request : 8;
        unsigned long long reserved : 32;
    } bits;
} Control;

typedef struct {
    unsigned char value;
    unsigned char reserved[3];
    int ready;
    unsigned char table[0x328];
} Channel;

typedef struct {
    unsigned char value;
    unsigned char reserved[3];
    int count;
} Reply;

extern Channel D_003cff40[];
extern int pad_update_dep_number(int), pad_has_buffer_changed(int);
extern Channel *pad_get_latest_buffer(int);
extern int sceDbcReceiveData(int, int, int *, unsigned char *);

unsigned char scePad2GetState(int channel)
{
    Reply reply;
    if (!D_003cff40[channel].ready && pad_update_dep_number(channel) < 0)
        return 0;
    if (pad_has_buffer_changed(channel)) {
        Channel *entry = pad_get_latest_buffer(channel);
        if (!entry->ready && pad_update_dep_number(channel) < 0) {
            D_003cff40[channel].ready = 0;
            return 0;
        }
        reply.value = entry->value;
    } else {
        Control control;
        control.bits.kind = 12;
        control.bits.mode = 2;
        control.bits.command = 1;
        control.bits.request = 1;
        if (sceDbcReceiveData(channel, (int)control.low, &reply.count, &reply.value) < 0)
            return 0;
    }
    return reply.value;
}
