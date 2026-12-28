/* The argument meanings remain provisional. Both backends share the same ABI. */
extern int D_0036c588;

typedef int Backend(int, int, int, int, int, int, int, int, int, int, int);
extern Backend adx_decode_stereo_keyed;
extern Backend adx_decode_stereo_keyed_mixed;

int adx_decode_stereo_keyed_select(int a, int b, int c, int d, int e, int f,
                 short g, short h, int i, short j, short k)
{
    if (D_0036c588 == 0)
        return adx_decode_stereo_keyed(a, b, c, d, e, f, g, h, i, j, k);
    return adx_decode_stereo_keyed_mixed(a, b, c, d, e, f, g, h, i, j, k);
}
