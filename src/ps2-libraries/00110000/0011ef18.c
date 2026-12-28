typedef struct { unsigned char data[384]; } Macroblock;

static inline Macroblock *DMA_ADDRESS(Macroblock *p)
{
    return (Macroblock *)(((unsigned)p & 0x0fffffffu) | 0x20000000u);
}

/* Set three uncached macroblock buffers: start, current and end pointers. */
void mpeg_init_frame_buffer_pointers(Macroblock **first, Macroblock **second, Macroblock **third,
                  Macroblock **first_copy, Macroblock **second_copy,
                  Macroblock **third_copy, Macroblock **first_end,
                  Macroblock **second_end, Macroblock **third_end,
                  Macroblock *base_a, Macroblock *base_b, Macroblock *base_c,
                  int width, int height)
{
    *first = DMA_ADDRESS(base_a);
    *second = DMA_ADDRESS(base_b);
    *third = DMA_ADDRESS(base_c);
    *first_copy = DMA_ADDRESS(base_a);
    *second_copy = DMA_ADDRESS(base_b);
    *third_copy = DMA_ADDRESS(base_c);
    *first_end = DMA_ADDRESS(base_a + width * height / 512);
    *second_end = DMA_ADDRESS(base_b + width * height / 512);
    *third_end = DMA_ADDRESS(base_c + width * height / 512);
}
