/* SH3_RODATA 0x003bc050 */
typedef struct {
    int finished;
    unsigned char reserved0[0x90];
    unsigned buffers[3];
    int indexes[3];
    unsigned char reserved1[0x28];
    int requested_mode;
    unsigned bytes;
    unsigned char reserved2[0x98];
    int mode;
    unsigned char reserved3[0x6a8];
    int stopped;
    unsigned char reserved4[0x24];
    int active;
} Decoder;

typedef struct {
    unsigned char reserved[0x40];
    Decoder *decoder;
} Owner;

extern const char D_003bc008[];
extern void mpeg_report_error_format(Decoder *, const char *, unsigned);
extern unsigned mpeg_next_picture_header(Decoder *);
extern int mpeg_flush_last_picture(Owner *);
extern int mpeg_decode_frame_or_fields(Owner *, int, unsigned);

int mpeg_decode_to_output(Owner *owner)
{
    unsigned mode = 1;
    int result = 0;
    Decoder *decoder = owner->decoder;

    decoder->finished = 0;
    if (decoder->bytes & 63) {
        mpeg_report_error_format(decoder, D_003bc008, decoder->bytes);
        return -1;
    }
    decoder->stopped = 0;
    for (;;) {
        if (result != -1) {
            do {
                mode = mpeg_next_picture_header(decoder);
            } while (mode && decoder->mode != decoder->requested_mode && decoder->active);
        }
        switch (mode) {
        case 0:
            mpeg_flush_last_picture(owner);
            decoder->finished = 1;
            break;
        case 1:
            decoder->indexes[2] = 0;
            decoder->indexes[1] = 0;
            decoder->indexes[0] = 0;
            result = mpeg_decode_frame_or_fields(owner, 0, decoder->buffers[0]);
            ++decoder->indexes[0];
            break;
        case 2:
            result = mpeg_decode_frame_or_fields(owner, decoder->indexes[1], decoder->buffers[1]);
            ++decoder->indexes[1];
            break;
        case 3:
        case 4:
            result = mpeg_decode_frame_or_fields(owner, decoder->indexes[2], decoder->buffers[2]);
            ++decoder->indexes[2];
            break;
        }
        if (decoder->stopped)
            return 1;
        if (decoder->finished)
            break;
    }
    return 1;
}


