/* Bitstream field roles are provisional; the layout matches the refill helper. */
typedef struct {
    unsigned long long bits;
    unsigned char *first;
    unsigned char *cursor;
    int available;
    unsigned long long position;
    unsigned char *base;
    unsigned char *end;
    int length;
} BitReader;

extern void mpeg_bits_skip(BitReader *, int);

void mpeg_bits_init(BitReader *reader, unsigned char *start, unsigned char *base, int length)
{
    reader->length = length;
    reader->first = start;
    reader->bits = 0;
    reader->cursor = start;
    reader->available = 0;
    reader->position = 0;
    reader->base = base;
    reader->end = base + length;
    /* Prime the bit buffer. */
    mpeg_bits_skip(reader, 0);
}
