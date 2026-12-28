/* Update the stream's access address and restart the requested mode. */
typedef struct {
    int flags;
    char data[0x1c];
    unsigned position;
    char reserved[0xc];
    unsigned address;
} Stream;
extern unsigned dma_convert_spr_address(unsigned);
extern void dma_wait_idle(Stream *);

void sceDmaSend(Stream *stream, unsigned address)
{
    unsigned prepared = dma_convert_spr_address(address);
    dma_wait_idle(stream);
    if (stream->address != ~0u)
        stream->address = prepared;
    stream->position = 0;
    stream->flags = (stream->flags & ~12) | 0x105;
}

