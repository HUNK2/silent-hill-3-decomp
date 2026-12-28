/* A colour that walks from red to green to blue and back, one step per call. */
static int step;
static const unsigned char ramp[4] = { 0, 40, 80, 120 };

unsigned highlight_next_color(void)
{
    int part;
    int level;
    int up;

    step = (step + 1) % 192;
    part = step / 64;
    level = step % 64;
    up = ramp[level / 16] + (level % 16) * 40 / 16;
    if (part == 0)
        return 0x80000000 | (160 - up) | (up << 8);
    if (part == 1)
        return 0x80000000 | ((160 - up) << 8) | (up << 16);
    return 0x80000000 | ((160 - up) << 16) | up;
}
