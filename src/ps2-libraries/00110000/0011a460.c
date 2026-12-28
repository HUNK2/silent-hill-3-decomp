typedef struct Decoder Decoder;

extern unsigned mpeg_get_bits(Decoder *, int);
extern void mpeg_decode_motion_vector(Decoder *, int *, int *, int, int, int, int, int);

void mpeg_decode_motion_vectors(Decoder *decoder, int vectors[2][2][2], int *extra,
                  int selected[2][2], int side, int count, int format,
                  int x_shift, int y_shift, int read_extra, int half_height)
{
    if (count == 1) {
        if (format == 0 && read_extra == 0)
            selected[1][side] = selected[0][side] = mpeg_get_bits(decoder, 1);
        mpeg_decode_motion_vector(decoder, vectors[0][side], extra, x_shift, y_shift,
                     read_extra, half_height, 0);
        vectors[1][side][0] = vectors[0][side][0];
        vectors[1][side][1] = vectors[0][side][1];
    } else {
        selected[0][side] = mpeg_get_bits(decoder, 1);
        mpeg_decode_motion_vector(decoder, vectors[0][side], extra, x_shift, y_shift,
                     read_extra, half_height, 0);
        selected[1][side] = mpeg_get_bits(decoder, 1);
        mpeg_decode_motion_vector(decoder, vectors[1][side], extra, x_shift, y_shift,
                     read_extra, half_height, 0);
    }
}

