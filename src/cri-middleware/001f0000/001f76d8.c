/* Decodes 18-byte ADPCM blocks with a scrambled scale and a two-tap predictor. */
extern const int D_003bfe30[16];

typedef unsigned char Byte;
typedef union {
    unsigned short word;
    Byte bytes[2];
} Header;

static inline short readHeader(const Byte *data)
{
    const Header *header = (const Header *)data;

    return header->bytes[1] | ((header->word << 8) & ~255);
}

int adx_decode_mono_keyed(const unsigned short *input, int blocks, short *output, short *history,
    short first, short second, unsigned short *state, short multiplier, short increment)
{
    const Byte *source = (const Byte *)input;
    int recent = history[0];
    int previous = history[1];
    int i;

    for (i = 0; i < blocks; i++) {
        short header = readHeader(source);
        int scale;
        int j;

        if (header & 0x8000) {
            return i;
        }
        source += 2;
        scale = ((header ^ *state) & 0x1fff) + 1;
        *state = (*state * multiplier + increment) & 0x7fff;
        for (j = 0; j < 32; j += 2) {
            int packed = (signed char)*source++;
            int sample;

            sample = ((first * recent + second * previous) >> 12) + (packed >> 4) * scale;
            previous = recent;
            if ((unsigned int)(sample + 0x8000) > 0xffff) {
                if (sample < -0x8000) {
                    sample = -0x8000;
                } else if (sample > 0x7fff) {
                    sample = 0x7fff;
                }
            }
            recent = sample;
            *output++ = recent;
            packed = D_003bfe30[packed & 15];
            sample = ((first * recent + second * previous) >> 12) + packed * scale;
            previous = recent;
            if ((unsigned int)(sample + 0x8000) > 0xffff) {
                if (sample < -0x8000) {
                    sample = -0x8000;
                } else if (sample > 0x7fff) {
                    sample = 0x7fff;
                }
            }
            recent = sample;
            *output++ = recent;
        }
    }
    history[0] = recent;
    history[1] = previous;
    return blocks;
}
