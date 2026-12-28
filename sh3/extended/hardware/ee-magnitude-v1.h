/* EE unary operations with an independent output, leaving the input
 * available to the caller when both values are live. */
static inline float sh3_magnitude_abs(float value)
{
    float result;
    asm {
        abs.s result, value
    }
    return result;
}

static inline float sh3_magnitude_sqrt(float value)
{
    float result;
    asm {
        sqrt.s result, value
    }
    return result;
}
