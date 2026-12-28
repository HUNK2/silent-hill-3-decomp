/* Align the IPU bit reader, then scan for a byte-aligned start-code prefix. */
extern void mpeg_ipu_wait_idle(void *);
extern void mpeg_skip_bits(void *, unsigned int);
extern unsigned int mpeg_peek_bits(void *, unsigned int);

void mpeg_next_start_code(void *reader)
{
    unsigned int skip;
    mpeg_ipu_wait_idle(reader);
    skip = (0u - (*(volatile unsigned int *)0x10002020u & 7u)) & 7u;
    if (skip)
        mpeg_skip_bits(reader, skip);
    while (mpeg_peek_bits(reader, 24) != 1)
        mpeg_skip_bits(reader, 8);
}
