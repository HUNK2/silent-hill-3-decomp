typedef struct {
    union {
        unsigned word;
        unsigned char size;
    } length;
    void *payload_destination;
    unsigned command;
    unsigned reserved;
} Packet;

typedef struct {
    const void *source;
    void *destination;
    unsigned size, flags;
} Transfer;

extern void *D_003c99e0;
extern void sceSifWriteBackDCache(const void *, int);
extern int isceSifSetDma(Transfer *, int), sceSifSetDma(Transfer *, int);

int sif_cmd_send_common(unsigned command, unsigned mode, Packet *packet, int packet_size,
                 const void *payload, void *destination, int size)
{
    volatile Transfer transfer[2];
    int count;
    if ((unsigned)packet_size - 16 > 96)
        return 0;

    count = 0;
    if (size > 0) {
        *(void *volatile *)&packet->payload_destination = destination;
        packet->length.word = packet->length.size | ((unsigned)size << 8);
        transfer[0].source = payload;
        transfer[0].destination = destination;
        ((Transfer *)transfer)[0].size = size;
        ((Transfer *)transfer)[0].flags = 0;
        count = 1;
        if (mode & 4)
            sceSifWriteBackDCache(payload, size);
    } else {
        packet->length.word = packet->length.size;
        packet->payload_destination = 0;
    }

    transfer[count].source = packet;
    transfer[count].destination = D_003c99e0;
    transfer[count].size = packet_size;
    packet->command = command;
    packet->length.size = (unsigned char)packet_size;
    transfer[count].flags = 0x44;
    ++count;
    sceSifWriteBackDCache(packet, packet_size);
    if (mode & 1)
        return isceSifSetDma((Transfer *)transfer, count);
    return sceSifSetDma((Transfer *)transfer, count);
}






