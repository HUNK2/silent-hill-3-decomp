extern int D_0036b540;
extern unsigned char D_0036b548[];
extern void *memset(void *, int, unsigned int);

void cri_peak_meter_init(void)
{
    int *references = &D_0036b540;
    if (*references == 0)
        memset(D_0036b548, 0, 0x180);
    ++*references;
}
