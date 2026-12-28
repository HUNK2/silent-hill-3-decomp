/* Convert the raw bits of a signed word loaded into the EE FPU.
 * Pass the float member of a word/float union. No floating arithmetic
 * is valid before the integer conversion. */
static inline float sh3_word_float(float bits)
{
    asm {
        cvt.s.w bits, bits
    }
    return bits;
}
