typedef struct Decoder Decoder;
extern short mpeg_ipu_decode_vlc(Decoder *, unsigned);
extern unsigned mpeg_get_bits(Decoder *, int);
extern int mpeg_apply_motion_delta(int *, int, int, int, int);
extern int mpeg_decode_dmvector(Decoder *);

/* Read and apply the horizontal and vertical motion adjustments. */
void mpeg_decode_motion_vector(Decoder *decoder, int *position, int *extra,
                  int x_shift, int y_shift, int read_extra,
                  int half_height, int paired)
{
    int direction, delta;
    direction = mpeg_ipu_decode_vlc(decoder, 2);
    if (x_shift && direction)
        delta = mpeg_get_bits(decoder, x_shift);
    else
        delta = 0;
    mpeg_apply_motion_delta(&position[0], x_shift, direction, delta, paired);
    if (read_extra)
        extra[0] = mpeg_decode_dmvector(decoder);

    direction = mpeg_ipu_decode_vlc(decoder, 2);
    if (y_shift && direction)
        delta = mpeg_get_bits(decoder, y_shift);
    else
        delta = 0;
    if (half_height)
        position[1] >>= 1;
    mpeg_apply_motion_delta(&position[1], y_shift, direction, delta, paired);
    if (half_height)
        position[1] *= 2;
    if (read_extra)
        extra[1] = mpeg_decode_dmvector(decoder);
}
