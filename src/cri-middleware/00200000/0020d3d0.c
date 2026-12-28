extern int D_00386cf0[];

/* Reads a seven-character code whose symbols are valid table indices. */
unsigned sj_tag_parse_size(const signed char code[7])
{
    unsigned value = D_00386cf0[code[0]];
    value = value * 16 + D_00386cf0[code[1]];
    value = value * 16 + D_00386cf0[code[2]];
    value = value * 16 + D_00386cf0[code[3]];
    value = value * 16 + D_00386cf0[code[4]];
    value = value * 16 + D_00386cf0[code[5]];
    return value * 16 + D_00386cf0[code[6]];
}
