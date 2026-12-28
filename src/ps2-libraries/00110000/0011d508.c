typedef struct Stream Stream;
typedef struct {
    unsigned scale;
    unsigned rate;
    unsigned fixed_rate;
    unsigned has_extension;
} Header;

extern unsigned mpeg_bits_read(Stream *, int);
extern void mpeg_bits_read_bit(Stream *);
extern unsigned mpeg_bits_peek(Stream *, int);
extern void mpeg_demux_system_header(Stream *, Header *);

/* Read the rate fields and skip the optional trailing bytes. */
int mpeg_demux_pack_header(Stream *stream, Header *header)
{
    unsigned flags, high_rate, low_rate, length, i = 0;
    mpeg_bits_read(stream, 34);
    flags = mpeg_bits_read(stream, 3);
    mpeg_bits_read_bit(stream);
    high_rate = mpeg_bits_read(stream, 15);
    mpeg_bits_read_bit(stream);
    low_rate = mpeg_bits_read(stream, 15);
    mpeg_bits_read_bit(stream);
    header->scale = mpeg_bits_read(stream, 9);
    mpeg_bits_read(stream, 30);
    length = mpeg_bits_read(stream, 3);
    header->fixed_rate = (flags >> 2) & 1;
    header->rate = (flags << 30) | (high_rate << 15) | low_rate;
    for (; i < length; ++i)
        mpeg_bits_read(stream, 8);
    if (mpeg_bits_peek(stream, 32) == 0x1bb) {
        header->has_extension = 1;
        mpeg_demux_system_header(stream, header);
    } else {
        header->has_extension = 0;
    }
    return 1;
}
