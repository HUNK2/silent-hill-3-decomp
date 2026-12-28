/* A native TI-mode value is a single 128-bit EE integer register.
 * The compiler selects the register and schedules both memory accesses.
 * The source and destination must be aligned to 16-byte boundaries. */
typedef unsigned int sh3_block __attribute__((mode(TI),aligned(16)));
static __inline__ void sh3_block_copy(void *out, const void *src)
{
    *(sh3_block *)out = *(const sh3_block *)src;
}
