typedef struct {
    unsigned int *write;
    unsigned int unused;
    unsigned int *last;
    unsigned int flags;
} Packet;

extern unsigned int *sceVif1PkTerminate(Packet *);

void sceVif1PkEnd(Packet *packet, unsigned int flags)
{
    unsigned int *last = sceVif1PkTerminate(packet);
    unsigned int *write = packet->write;
    packet->last = last;
    *write++ = flags | 0x70000000u;
    packet->flags = 0;
    packet->write = write + 1;
    *write = 0;
}
