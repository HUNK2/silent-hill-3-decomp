/* Round a scalar product on the EE FPU independently of the
 * accumulator, even when a scale factor is known at compile time. */
static inline float sh3_product(float a, float b)
{
    float result;
    asm {
        mul.s result, a, b
    }
    return result;
}
