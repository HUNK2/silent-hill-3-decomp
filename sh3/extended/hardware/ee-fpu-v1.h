/* Single precision hardware primitives. All metrics use the EE accumulator.
 * For min/max, preserve the EE comparison and signed-zero behavior.
 */
static inline float sh3_fpu_clamp(float value, float low, float high)
{
    asm {
        max.s value, value, low
        min.s value, value, high
    }
    return value;
}

static inline float sh3_fpu_distance_xz(const float *a, const float *b)
{
    float d;
    asm {
        lwc1 d, 0(a)
        lwc1 f8, 0(b)
        lwc1 f9, 8(a)
        lwc1 f10, 8(b)
        sub.s d, d, f8
        sub.s f9, f9, f10
        mula.s d, d
        madd.s d, f9, f9
        sqrt.s d, d
    }
    return d;
}

static inline float sh3_fpu_dot3(const float *a, const float *b)
{
    float dot;
    asm {
        lwc1 dot, 0(a)
        lwc1 f8, 0(b)
        lwc1 f9, 4(a)
        lwc1 f10, 4(b)
        mula.s dot, f8
        lwc1 dot, 8(a)
        lwc1 f8, 8(b)
        madda.s f9, f10
        madd.s dot, dot, f8
    }
    return dot;
}

static inline int sh3_fpu_to_int(float value)
{
    int word;
    asm {
        cvt.w.s value, value
        mfc1 word, value
    }
    return word;
}

/* Convert to a signed word and subtract one when the input sign bit
 * is set. This also affects negative integers and negative zero.
 */
static inline int sh3_fpu_trunc_minus_sign(float value)
{
    int word;
    asm {
        mfc1 word, value
        addi t7, zero, 1
        slt word, word, zero
        cvt.w.s value, value
        movz t7, zero, word
        mfc1 word, value
        sub word, word, t7
    }
    return word;
}

static inline float sh3_fpu_min(float value, float limit)
{
    asm {
        min.s value, value, limit
    }
    return value;
}

static inline float sh3_fpu_max(float value, float limit)
{
    asm {
        max.s value, value, limit
    }
    return value;
}
