/* Finish the video decode operation using the configured output layout. */
typedef struct {
    unsigned char pad0[0x118];
    int rowCount;
    unsigned char pad1[4];
    int error;
    unsigned char pad2[0x50];
    int layout;
    unsigned char pad3[0x44];
    void *packed;
    unsigned char pad4[0xc];
    void *plane1;
    unsigned char pad5[0xc];
    void *plane2;
} Decoder;

extern const char D_003bc068[];
extern void mpeg_report_error(Decoder *, const char *, ...);
extern void mpeg_output_frame_picture(Decoder *, void *, int);
extern void mpeg_output_field_pair(Decoder *, void *, void *, int);

void mpeg_output_pending_picture(Decoder *decoder)
{
    int count = decoder->rowCount;
    if (decoder->error) {
        mpeg_report_error(decoder, D_003bc068, count);
    } else if (decoder->layout == 3) {
        mpeg_output_frame_picture(decoder, decoder->packed, count - 1);
    } else {
        mpeg_output_field_pair(decoder, decoder->plane1, decoder->plane2, count - 1);
    }
    decoder->error = 0;
}
