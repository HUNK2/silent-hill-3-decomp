/* Apply EE single-precision operations to a register operand in place. */
static inline float sh3_unary_abs(float value)
{
    asm {
        abs.s value, value
    }
    return value;
}

static inline float sh3_unary_sqrt(float value)
{
    asm {
        sqrt.s value, value
    }
    return value;
}
