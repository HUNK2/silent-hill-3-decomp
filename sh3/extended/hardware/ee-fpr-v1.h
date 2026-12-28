/* Move one integer word into the EE floating point register file
 * without converting it. The word can hold packed floating-point bits
 * or the signed input of a subsequent CVT.S.W operation. */
static inline float sh3_fpr_bits(unsigned word)
{
    float raw;
    asm {
        mtc1 word, raw
    }
    return raw;
}

/* Interpret the raw FPR contents as a signed 32-bit integer and
 * convert that integer to single precision. No intermediate arithmetic
 * is valid on the raw representation. */
static inline float sh3_fpr_convert(float raw)
{
    asm {
        cvt.s.w raw, raw
    }
    return raw;
}
