/* Stream types and field names are provisional. */
typedef struct Stream Stream;
extern unsigned mpeg_bits_read(Stream *, int);
extern unsigned mpeg_bits_peek(Stream *, int);

int candidate(Stream *p)
{
    mpeg_bits_read(p, 0x38);
    mpeg_bits_read(p, 0x28);
    while (mpeg_bits_peek(p, 1) == 1) mpeg_bits_read(p, 0x18);
    return 1;
}
