/* Align a word cursor and clear the padding before the next packet field. */
typedef struct { unsigned *write; } Packet;

void sceVif1PkAlign(Packet *packet, unsigned alignment, unsigned prefix)
{
    /* Callers use alignment exponents for which this shift is below 32. */
    unsigned shift = 32 - ((alignment + 2) & 31);
    unsigned mask = ~0u >> shift;
    unsigned address = (unsigned)packet->write;
    unsigned next = (address & ~mask) + prefix * 4;

    if (next < address)
        next += mask + 1;
    while ((unsigned)packet->write < next)
        *packet->write++ = 0;
}

