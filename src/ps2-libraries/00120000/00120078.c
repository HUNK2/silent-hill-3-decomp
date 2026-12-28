typedef struct {
    unsigned int *write;
    unsigned int unused;
    unsigned int *last;
} Packet;

unsigned int *sceVif1PkTerminate(Packet *packet)
{
    unsigned int *write = packet->write;
    unsigned int *last = packet->last;
    while ((unsigned int)write & 0xc)
        *write++ = 0;
    if (last) {
        int distance = (char *)write - (char *)last;
        int count = (distance >> 4) - 1;
        *last += count;
    }
    packet->write = write;
    packet->last = 0;
    return write;
}

