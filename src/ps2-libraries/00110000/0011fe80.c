/* Packet layout follows FUN_0011fd38. The type of the pending field is
   inferred: it is cleared as a pointer. */
typedef struct {
    unsigned int *write;
    unsigned int reserved;
    unsigned int *last;
    unsigned int *pending;
} Packet;

extern unsigned int *sceVif0PkTerminate(Packet *);

void sceVif0PkCall(Packet *packet, unsigned int address, unsigned int tag)
{
    unsigned int *write;

    packet->last = sceVif0PkTerminate(packet);
    write = packet->write;
    *write = tag | 0x50000000u;
    write++;
    *write = address & 0x9fffffffu;
    packet->write = write + 1;
    packet->pending = 0;
}
