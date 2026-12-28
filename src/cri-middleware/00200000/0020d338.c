extern unsigned char D_00386cd8[16];

void sj_tag_format_size(int input, unsigned char out[7])
{
    out[6] = D_00386cd8[input & 15];
    input >>= 4;
    out[5] = D_00386cd8[input & 15];
    input >>= 4;
    out[4] = D_00386cd8[input & 15];
    input >>= 4;
    out[3] = D_00386cd8[input & 15];
    input >>= 4;
    out[2] = D_00386cd8[input & 15];
    input >>= 4;
    out[1] = D_00386cd8[input & 15];
    input >>= 4;
    out[0] = D_00386cd8[input & 15];
}
