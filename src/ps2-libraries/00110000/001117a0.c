/* Obtain a decimal scaling factor for a nonnegative exponent. */
extern const double D_003bb6c8[];

double _mprec_log10(int exponent)
{
    double scale = 1.0;
    if (exponent < 24)
        return D_003bb6c8[exponent];
    for (; exponent > 0; --exponent)
        scale *= 10.0;
    return scale;
}
