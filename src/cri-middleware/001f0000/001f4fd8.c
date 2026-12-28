typedef struct {
    char fields[0x98];
    short primary, secondary;
} State;

int adxb_get_sample_bits(const State *s)
{
    if (s->primary == 0)
        return 16;
    if (s->primary == 2) {
        if (s->secondary == 2)
            return 4;
        return s->secondary == 1 ? 8 : 16;
    }
    if (s->primary == 1)
        return s->secondary == 2 ? 4 : 16;
    return 16;
}
