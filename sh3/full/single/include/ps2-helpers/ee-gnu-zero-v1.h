/* Clear one aligned 16-byte field as a native EE integer. */
typedef unsigned int sh3_zero_block __attribute__((mode(TI),aligned(16)));

static __inline__ void sh3_zero_block_at(void *out)
{
    *(sh3_zero_block *)out = 0;
}
