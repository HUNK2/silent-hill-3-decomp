typedef struct {
    int fields[4];
    int length;
    unsigned digits[1];
} Number;

/* The representations carry at least one digit. */
int __mcmp(const Number *a, const Number *b)
{
    int first_length = a->length;
    int length = b->length;
    int difference = first_length - length;
    const unsigned *low, *other, *pa, *pb;
    if (difference)
        return difference;
    low = a->digits;
    other = b->digits;
    pa = low + length;
    pb = other + length;
    do {
        unsigned x = *--pa;
        unsigned y = *--pb;
        if (x != y)
            return x < y ? -1 : 1;
    } while (pa > low);
    return 0;
}



