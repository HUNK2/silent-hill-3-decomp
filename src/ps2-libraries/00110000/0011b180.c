/* The picture coding extension updates both decoder and hardware fields. */
typedef struct {
    unsigned char reserved0[0xd4];
    unsigned default_kind;
    unsigned char reserved1[0x8c];
    unsigned motion_code[4];
    unsigned kind;
    unsigned upper_first;
    unsigned frame_motion;
    unsigned concealment;
    unsigned extra_motion;
    unsigned repeat_picture;
} Decoder;
extern unsigned mpeg_get_bits(Decoder *, int);

void mpeg_parse_picture_coding_ext(Decoder *decoder)
{
    unsigned field;

    decoder->motion_code[0] = mpeg_get_bits(decoder, 4);
    decoder->motion_code[1] = mpeg_get_bits(decoder, 4);
    decoder->motion_code[2] = mpeg_get_bits(decoder, 4);
    decoder->motion_code[3] = mpeg_get_bits(decoder, 4);
    field = mpeg_get_bits(decoder, 2);
    {
        volatile unsigned *control = (volatile unsigned *)0x10002010;
        *control = (*control & 0xfffcffffu) | (field << 16);
    }
    field = mpeg_get_bits(decoder, 2);
    decoder->kind = field;
    if (!decoder->default_kind)
        decoder->default_kind = field;
    decoder->upper_first = mpeg_get_bits(decoder, 1);
    decoder->frame_motion = mpeg_get_bits(decoder, 1);
    decoder->concealment = mpeg_get_bits(decoder, 1);
    field = mpeg_get_bits(decoder, 1);
    *(volatile unsigned *)0x10002010 = (*(volatile unsigned *)0x10002010 & 0xffbfffffu) | (field << 22);
    field = mpeg_get_bits(decoder, 1);
    *(volatile unsigned *)0x10002010 = (*(volatile unsigned *)0x10002010 & 0xffdfffffu) | (field << 21);
    field = mpeg_get_bits(decoder, 1);
    *(volatile unsigned *)0x10002010 = (*(volatile unsigned *)0x10002010 & 0xffefffffu) | (field << 20);
    decoder->extra_motion = mpeg_get_bits(decoder, 1);
    mpeg_get_bits(decoder, 1);
    decoder->repeat_picture = mpeg_get_bits(decoder, 1);
    if (mpeg_get_bits(decoder, 1)) {
        mpeg_get_bits(decoder, 1);
        mpeg_get_bits(decoder, 3);
        mpeg_get_bits(decoder, 1);
        mpeg_get_bits(decoder, 7);
        mpeg_get_bits(decoder, 8);
    }
}
