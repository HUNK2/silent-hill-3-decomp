extern int D_00381bd8;
extern unsigned char D_00381be0[];
extern void *memset(void *, int, unsigned int);

void sj_mem_init(void)
{
    int *references = &D_00381bd8;
    if (*references == 0)
        memset(D_00381be0, 0, 0x480);
    ++*references;
}
