/* Field meanings are inferred from the stores. Output blocks are 384 bytes. */
typedef struct {
    int output;
    int reserved0;
    int skipped;
    int interlaced;
    int decoded;
    int reserved1[75];
} Macroblock;
typedef struct {
    int base;
    int reserved[3];
    int height;
} Frame;
typedef struct {
    char reserved0[0x11c];
    int error;
    char reserved1[0xc];
    int width;
    char reserved2[0x44];
    int picture_type;
    char reserved3[0x48];
    Frame *current;
    char reserved4[0xc];
    Frame *top;
    char reserved5[0xc];
    Frame *bottom;
    char reserved6[0x4d4];
    Macroblock blocks[1]; /* two entries */
    char reserved7[0x18];
    int slot;
} Decoder;
extern char D_003bbca0[];
extern void mpeg_report_error_format(Decoder *, char *, ...);
extern int mpeg_motion_compensation(Decoder *, int, int, int, int, int, int, int);
extern void mpeg_start_reference_to_spr_dma(Decoder *);

int mpeg_process_macroblock(Decoder *decoder, int index, int kind, int flags, int mode,
                 int a, int b, int d)
{
    int x = index % decoder->width;
    int y = index / decoder->width;
    int left = x * 16;
    int top = y * 16;
    int skip = flags & 1;
    Frame *frame;

    if (skip) {
        while ((*(volatile unsigned *)0x1000d400 >> 8) & 1) {
        }
        decoder->blocks[decoder->slot].decoded = 0;
    } else {
        if (mode < 1 || mode > 3) {
            mpeg_report_error_format(decoder, D_003bbca0, mode);
            decoder->error = 1;
            return 0;
        }
        mpeg_motion_compensation(decoder, left, top, flags, mode, a, b, d);
        while ((*(volatile unsigned *)0x1000d400 >> 8) & 1) {
        }
        mpeg_start_reference_to_spr_dma(decoder);
        decoder->blocks[decoder->slot].decoded = 1;
    }
    if (kind == 1 && (flags & 2))
        decoder->blocks[decoder->slot].interlaced = 1;
    else
        decoder->blocks[decoder->slot].interlaced = 0;
    decoder->blocks[decoder->slot].skipped = skip;
    if (decoder->picture_type == 3) {
        decoder->blocks[decoder->slot].output = decoder->current->base
            + 384 * (x * decoder->current->height + y);
    } else {
        frame = decoder->picture_type == 2 ? decoder->bottom : decoder->top;
        decoder->blocks[decoder->slot].output = frame->base
            + 384 * (x * frame->height + y);
    }
    return 1;
}
