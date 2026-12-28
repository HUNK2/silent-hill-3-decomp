/* Converts a particular address segment into its uncached alias. */
unsigned int dma_convert_spr_address(unsigned int x)
{
    if ((x >> 28) == 7) {
        x &= 0x0fffffffU;
        x |= 0x80000000U;
    }
    return x;
}
