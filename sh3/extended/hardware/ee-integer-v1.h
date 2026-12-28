/* Signed EE integer selection. The two tests in clamp both compare
 * the original value. Call with low <= high. */
static inline int sh3_int_clamp(int value, int low, int high)
{
    asm {
        slt t6, value, low
        slt t7, high, value
        movn value, low, t6
        movn value, high, t7
    }
    return value;
}

static inline int sh3_int_min(int a, int b)
{
    asm {
        slt t7, a, b
        movn b, a, t7
    }
    return b;
}

static inline int sh3_int_max(int a, int b)
{
    asm {
        slt t7, b, a
        movn b, a, t7
    }
    return b;
}
