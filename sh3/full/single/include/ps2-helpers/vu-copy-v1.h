/* Aligned 128-bit vector transfer through VU0. */
static inline void sh3_vector_copy(const void *from, void *to)
{
    asm {
        lqc2 vf4, 0(from)
        sqc2 vf4, 0(to)
    }
}
