/* RPC command layout and maximum caller payload lengths are provisional. */
typedef union {
    unsigned long long word;
    struct {
        unsigned long long kind : 14;
        unsigned long long mode : 2;
        unsigned long long command : 8;
        unsigned long long request : 8;
        unsigned long long reserved : 32;
    } bits;
} Control;
typedef struct {
    unsigned second_size, first_size;
    unsigned char payload[40];
} Request;

extern void *memcpy(void *, const void *, unsigned int);
extern int sceDbcSendData2(int, unsigned long long, const int *, const Request *);

int sceVibSetActParam(int channel, unsigned second_size, const void *second,
                  unsigned first_size, const void *first)
{
    Control control;
    Request request;
    int count;
    control.bits.kind = 11;
    control.bits.mode = 1;
    control.bits.command = 3;
    count = 40;
    control.bits.request = 1;
    request.first_size = first_size;
    memcpy(request.payload, first, first_size);
    first_size += (unsigned)&request;
    request.second_size = second_size;
    memcpy((void *)(first_size + 8), second, second_size);
    return sceDbcSendData2(channel, control.word, &count, &request);
}
