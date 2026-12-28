/* Uses the first field as a packet write cursor. */
typedef struct { unsigned *write; } Packet;
extern int sceVif0PkTerminate(Packet *);

void sceVif0PkRef(Packet *packet, unsigned address, unsigned tag,
                  unsigned first, unsigned second, unsigned flags)
{
    sceVif0PkTerminate(packet);
    tag |= 0x30000000u;
    flags |= tag;
    *packet->write++ = flags;
    address &= 0x9fffffffu;
    packet->write[0] = address;
    packet->write[1] = first;
    packet->write[2] = second;
    packet->write += 3;
}


