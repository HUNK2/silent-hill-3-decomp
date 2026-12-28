typedef struct {
    unsigned int *cursor;
    unsigned int metadata[2];
    unsigned int *last;
} Packet;

extern void sceVif1PkAlign(Packet *, int, int);

void sceVif1PkOpenDirectCode(Packet *packet, int end)
{
    unsigned int *header;
    unsigned int tag;
    sceVif1PkAlign(packet, 2, 3);
    tag = end ? 0xd0000000u : 0x50000000u;
    header = packet->cursor;
    packet->last = header;
    packet->cursor = header + 1;
    *header = tag;
}
