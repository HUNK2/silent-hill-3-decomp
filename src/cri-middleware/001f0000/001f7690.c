/* Select the paired decoder. Input and output sample formats are inferred. */
extern int D_0036c588;
extern int adx_decode_stereo(const unsigned char *, int, short *, short *, short *, short *, short, short);
extern int adx_decode_stereo_mixed(const unsigned char *, int, short *, short *, short *, short *, short, short);

int adx_decode_stereo_select(const unsigned char *data, int blocks, short *left, short *leftHistory,
                 short *right, short *rightHistory, short coef1, short coef2)
{
    if (!D_0036c588)
        return adx_decode_stereo(data, blocks, left, leftHistory, right, rightHistory, coef1, coef2);
    return adx_decode_stereo_mixed(data, blocks, left, leftHistory, right, rightHistory, coef1, coef2);
}
