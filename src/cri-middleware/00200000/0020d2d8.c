typedef struct {
    unsigned start;
    int length;
} Range;

void sj_split_chunk(const Range *input, int limit, Range *prefix, Range *tail)
{
    *prefix = *input;
    tail->length = prefix->length;
    if (limit < prefix->length)
        prefix->length = limit;
    tail->length -= prefix->length;
    if (!tail->length)
        tail->start = 0;
    else {
        const volatile Range *range = prefix;
        unsigned start = range->start;
        int length = range->length;
        tail->start = start + length;
    }
}
