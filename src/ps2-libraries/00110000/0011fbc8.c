/* The packet's metadata field at offset eight is provisional. */
typedef struct {
    unsigned *write;
    unsigned reserved;
    int previous;
} Packet;
extern int sceGifPkTerminate(Packet *);

void sceGifPkEnd(Packet *packet, unsigned first, unsigned second, unsigned tag)
{
    unsigned *write;
    unsigned previous;
    previous = sceGifPkTerminate(packet);
    write = packet->write;
    tag |= 0x70000000u;
    do { packet->previous = previous; } while (0);
    *write = tag;
    ++write;
    write[1] = first;
    write[2] = second;
    write[0] = 0;
    packet->write = write + 3;
}
