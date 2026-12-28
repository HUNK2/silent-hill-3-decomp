/* Word view of a float, as in the newlib math sources. */
typedef union {
    float value;
    unsigned int word;
} FloatShape;

/* copysignf: magnitude bits of x with the sign bit of y. */
float copysignf(float x, float y)
{
    unsigned int ix, iy;

    do {
        FloatShape shape;
        shape.value = x;
        ix = shape.word;
    } while (0);
    do {
        FloatShape shape;
        shape.value = y;
        iy = shape.word;
    } while (0);
    do {
        FloatShape shape;
        shape.word = (ix & 0x7fffffff) | (iy & 0x80000000);
        x = shape.value;
    } while (0);
    return x;
}
