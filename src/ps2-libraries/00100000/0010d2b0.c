void *bsearch(const void *key, const void *table, unsigned count,
                   unsigned size, int (*compare)(const void *, const void *))
{
    unsigned first = 0;
    unsigned middle;
    const char *element;
    int order;

    if (count == 0 || size == 0)
        return 0;
    while (first < count) {
        middle = (first + count) / 2;
        element = (const char *)table + middle * size;
        order = compare(key, element);
        if (order < 0)
            count = middle;
        else if (order > 0)
            first = middle + 1;
        else
            return (void *)element;
    }
    return 0;
}
