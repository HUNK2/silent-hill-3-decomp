/* Field interpretations follow the adjacent stream update at 00115bc0. */
typedef struct {
    int flags;
    char data[12];
    unsigned address;
    char reserved[12];
    unsigned position;
} Stream;
extern unsigned dma_convert_spr_address(unsigned);
extern void dma_wait_idle(Stream *);

void sceDmaSendI(Stream *stream, unsigned address, unsigned position)
{
    unsigned prepared = dma_convert_spr_address(address);
    dma_wait_idle(stream);
    if (stream->address != ~0u)
        stream->address = prepared;
    stream->position = position;
    stream->flags = (stream->flags & ~12) | 0x109;
}

