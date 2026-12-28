typedef union {
    float value;
    unsigned int word;
} FloatShape;

/* Absolute value through the word representation (newlib fabsf style). */
float fabsf(float x)
{
    unsigned int ix;

    do {
        FloatShape shape;
        shape.value = x;
        ix = shape.word;
    } while (0);
    do {
        FloatShape shape;
        shape.word = ix & 0x7fffffff;
        x = shape.value;
    } while (0);
    return x;
}
