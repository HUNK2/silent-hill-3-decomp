typedef struct {
    unsigned *write;
    unsigned reserved;
    unsigned int *previous;
    unsigned *open_tag;
} Packet;
extern unsigned int *sceVif1PkTerminate(Packet *);

void sceVif1PkCall(Packet *packet, unsigned address, unsigned tag)
{
    unsigned int *previous = sceVif1PkTerminate(packet);

    *packet->write++ = tag | 0x50000000u;
    packet->previous = previous;
    *packet->write++ = address & 0x9fffffffu;
    packet->open_tag = 0;
}
