/* The stream layout and callee return type are provisional. */
typedef struct Stream Stream;
extern unsigned int mpeg_bits_peek(Stream *stream, int bits);
extern void mpeg_bits_skip(Stream *stream, int bits);

unsigned int candidate(Stream *stream)
{
    unsigned int bit = mpeg_bits_peek(stream, 1);
    mpeg_bits_skip(stream, 1);
    return bit;
}
