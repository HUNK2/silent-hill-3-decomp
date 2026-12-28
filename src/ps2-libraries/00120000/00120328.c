typedef union {
    unsigned long long word;
    struct {
        unsigned long long flags : 58;
        unsigned long long mode : 2;
        unsigned long long registers : 4;
    } bits;
} PacketTag;
typedef struct {
    unsigned *write;
    unsigned reserved[4];
    PacketTag *header;
} Packet;

void sceVif1PkCloseGifTag(Packet *packet)
{
    PacketTag *header = packet->header;
    unsigned *end = packet->write;
    PacketTag tag = *header;
    unsigned words = (((char *)end - (char *)header) >> 3) - 2;
    unsigned mode = (unsigned)(tag.word >> 58) & 3;
    unsigned loops = words;
    unsigned *write;

    if (mode != 1)
        loops = words >> 1;
    if (mode != 2) {
        unsigned registers = tag.bits.registers;
        if (!registers)
            registers = 16;
        loops = (loops + registers - 1) / registers;
    }
    write = end;
    packet->header = 0;
    header->word = tag.word + loops;
    while ((unsigned)write & 12)
        *write++ = 0;
    packet->write = write;
}


