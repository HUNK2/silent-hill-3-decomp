/* Signed lane-wise minimum of two EE quadwords. Each 32-bit word
 * compares independently. The entire 128-bit result is returned. */
static inline __int128 sh3_minword(__int128 a, __int128 b)
{
    __int128 result;
    asm {
        pminw result, a, b
    }
    return result;
}
