typedef struct { unsigned *write; } Packet;
extern void sceVif0PkRef(Packet *, unsigned, unsigned,
                         unsigned, unsigned, unsigned);

/* Transfer a range in chunks of at most 128 quadwords. */
void sceVif0PkRefMpg(Packet *packet, unsigned short destination,
                  unsigned address, unsigned remaining, unsigned first)
{
    while (remaining) {
        unsigned chunk = remaining <= 128 ? remaining : 128;
        unsigned command = destination | (((chunk * 2) & 255) << 16) | 0x4a000000u;
        remaining -= chunk;
        sceVif0PkRef(packet, address, chunk, first, command, 0);
        address += chunk * 16;
        destination += chunk * 2;
        first = 0;
    }
}

