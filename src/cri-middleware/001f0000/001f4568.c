/* Set up a decoder state from an MPEG audio frame header. The output fields
 * are volatile (the compiler keeps their stores in source order); the three
 * input fields are not. Field meanings are inferred from their use. */
typedef struct {
    unsigned char p0[2];
    volatile unsigned short f2;
    unsigned char p1[0xd - 4];
    volatile unsigned char fD;
    volatile signed char fE;
    volatile unsigned char fF;
    volatile int f10;
    volatile int f14;
    volatile int f18;
    unsigned char p2[0x3c - 0x1c];
    int f3c;
    int f40;
    int f44;
    unsigned char p3[0x50 - 0x48];
    volatile int f50;
    volatile int f54;
    volatile int f58;
    volatile int f5c;
    volatile int f60;
    volatile int f64;
    unsigned char p4[0x8c - 0x68];
    volatile int f8c;
    unsigned char p5[0x98 - 0x90];
    volatile unsigned short f98;
    unsigned char p6[0xbc - 0x9a];
    int fBC;
} S;
typedef struct { unsigned char p0[2]; unsigned char f2; unsigned char f3; } B;
extern const int D_003bfd90[4];
int adxb_decode_header_mpeg(S *state, const B *header, int length)
{
    int channels, rate;

    if (state->fBC == 0)
        return 0;
    if (length < 4)
        return 0;
    rate = D_003bfd90[(header->f2 >> 2) & 3];
    channels = (header->f3 >> 6) == 3 ? 1 : 2;
    state->f2 = 1;
    state->f14 = rate;
    state->fD = 0x10;
    state->f18 = 0x7fffffff;
    state->fF = 0x7f;
    state->f98 = 0xb;
    state->f50 = channels;
    state->f54 = 0x7f;
    state->f58 = 0x480;
    state->f5c = state->f3c;
    state->f60 = state->f40;
    state->f64 = state->f44;
    state->f8c = 0;
    state->fE = channels;
    state->f10 = 0x480;
    return 1;
}
