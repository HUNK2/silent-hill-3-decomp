/* The meaning of the two mode-specific offsets is provisional. */
unsigned candidate(int mode, unsigned a, unsigned b, unsigned stride)
{
    if (!mode) return (a + stride + b + 33) / stride * stride - b;
    return (a + stride + b + 57) / stride * stride - b;
}
