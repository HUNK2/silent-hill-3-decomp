/* Preserve the raw 32-bit representation of a floating point value
 * when transferring between the EE floating point and integer units.
 * This is a bit transfer, with no rounding or type conversion. */
static inline int sh3_float_word(float value)
{
    int word;
    asm {
        mfc1 word, value
    }
    return word;
}
