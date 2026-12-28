/* Decodes interleaved 18-byte ADPCM blocks for two channels with scrambled scales. */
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

int adx_decode_stereo_keyed(const Byte *input, int blocks, short *left, short *leftHistory,
    short *right, short *rightHistory, short first, short second,
    unsigned short *state, short multiplier, short increment)
{
    const Byte *source = input;
    int l = leftHistory[0];
    int pl = leftHistory[1];
    int r = rightHistory[0];
    int pr = rightHistory[1];
    int i;
    int pairs = blocks / 2;

    for (i = 0; i < pairs; i++) {
        short header;
        int key;
        int leftScale;
        int rightScale;
        int j;

        header = readHeader(source);
        if (header & 0x8000) {
            return i * 2;
        }
        leftScale = ((header ^ *state) & 0x1fff) + 1;
        key = (*state * multiplier + increment) & 0x7fff;
        *state = key;
        header = ((const Header *)(source + 18))->bytes[1]
            | ((((const Header *)(source + 18))->word << 8) & ~255);
        if (header & 0x8000) {
            return i * 2;
        }
        rightScale = ((header ^ key) & 0x1fff) + 1;
        *state = (multiplier * key + increment) & 0x7fff;
        source += 2;
        for (j = 0; j < 32; j += 2) {
            Byte leftByte = source[0];
            Byte rightByte = source[18];
            int leftData;
            int rightData;
            int leftResidual;
            int rightResidual;
            int sample;

            source++;
            leftData = (signed char)leftByte;
            rightData = (signed char)rightByte;
            leftResidual = (leftData >> 4) * leftScale;
            rightResidual = (rightData >> 4) * rightScale;
            sample = ((first * l + second * pl) >> 12) + leftResidual;
            pl = l;
            if ((unsigned int)(sample + 0x8000) > 0xffff) {
                if (sample < -0x8000) {
                    sample = -0x8000;
                } else if (sample > 0x7fff) {
                    sample = 0x7fff;
                }
            }
            l = sample;
            sample = ((first * r + second * pr) >> 12) + rightResidual;
            if ((unsigned int)(sample + 0x8000) > 0xffff) {
                if (sample < -0x8000) {
                    sample = -0x8000;
                } else if (sample > 0x7fff) {
                    sample = 0x7fff;
                }
            }
            pr = r;
            r = sample;
            *left++ = l;
            *right++ = r;
            leftData = D_003bfe30[leftData & 15];
            rightData = D_003bfe30[rightData & 15];
            sample = ((first * l + second * pl) >> 12) + leftData * leftScale;
            pl = l;
            if ((unsigned int)(sample + 0x8000) > 0xffff) {
                if (sample < -0x8000) {
                    sample = -0x8000;
                } else if (sample > 0x7fff) {
                    sample = 0x7fff;
                }
            }
            l = sample;
            sample = ((first * r + second * pr) >> 12) + rightData * rightScale;
            if ((unsigned int)(sample + 0x8000) > 0xffff) {
                if (sample < -0x8000) {
                    sample = -0x8000;
                } else if (sample > 0x7fff) {
                    sample = 0x7fff;
                }
            }
            pr = r;
            r = sample;
            *left++ = l;
            *right++ = r;
        }
        source += 18;
    }
    leftHistory[0] = l;
    leftHistory[1] = pl;
    rightHistory[0] = r;
    rightHistory[1] = pr;
    return blocks;
}
