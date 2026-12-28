typedef struct {
    unsigned char marker, tag;
} Header;

int adxb_is_mpeg_audio(unsigned input)
{
    const Header *header = (const Header *)input;
    unsigned tag;
    input = 255;
    if (header->marker != input)
        return 0;
    tag = header->tag;
    return ((tag + 4) & 255) < 2;
}
