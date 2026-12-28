/* ADPCM: two samples per byte, each table giving one expanded nibble. */
extern const float D_003c05d0[256], D_003c09d0[256];

int adx_decode_mono(const unsigned char *input, int blocks, short *output,
    short *history, short coefficient0, short coefficient1)
{
    int block = 0;
    const unsigned char *cursor = input;
    int sample;
    short scaleWord;
    unsigned code;
    float level, evenPrediction, oddPrediction;
    float a, b;
    float recent, older;
    float scale;
    float olderWeight, recentWeight;

    a = (float)(coefficient0 * 16);
    b = (float)(coefficient1 * 16);
    recent = (float)(history[0] * 65536);
    older = (float)(history[1] * 65536);
    recentWeight = a * (1.0f / 65536.0f);
    olderWeight = b * (1.0f / 65536.0f);

    for (; block < blocks; block++) {
        scaleWord = (*(const unsigned short *)cursor << 8) & ~0xff;
        scaleWord |= cursor[1];
        if (scaleWord & 0x8000)
            return block;
        cursor += 2;
        scale = (float)((scaleWord & 0x1fff) + 1);
        for (sample = 0; sample < 32; sample += 2) {
            code = *cursor++;
            level = D_003c05d0[code];
            evenPrediction = recentWeight * recent + olderWeight * older;
            older = recent;
            recent = evenPrediction + level * scale;
            *output++ = (int)recent >> 16;
            level = D_003c09d0[code];
            oddPrediction = recentWeight * recent + olderWeight * older;
            older = recent;
            recent = oddPrediction + level * scale;
            *output++ = (int)recent >> 16;
        }
    }

    history[0] = (int)recent >> 16;
    history[1] = (int)older >> 16;
    return blocks;
}
