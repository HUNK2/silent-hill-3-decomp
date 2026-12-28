extern int D_00382098;
extern unsigned char D_003820a0[];
extern void *memset(void *, int, unsigned int);

void sj_ring_finish(void)
{
    int *references = &D_00382098;
    if (--*references == 0)
        memset(D_003820a0, 0, 0x4000);
}
