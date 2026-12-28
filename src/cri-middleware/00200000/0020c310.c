/* The status read is unused; the counter initializes its buffer on the first use. */
extern volatile int D_00382060;
extern int D_00382098;
extern unsigned char D_003820a0[];
extern void *memset(void *, int, unsigned int);

void sj_ring_init(void)
{
    int *counter = &D_00382098;
    int previous = *counter;
    (void)D_00382060;
    if (previous == 0)
        memset(D_003820a0, 0, 0x4000);
    ++*counter;
}
