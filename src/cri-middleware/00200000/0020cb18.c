extern int D_003860d0;
extern unsigned char D_003860d8[];
extern void *memset(void *, int, unsigned int);

void sj_uni_init(void)
{
    int *references = &D_003860d0;
    if (*references == 0)
        memset(D_003860d8, 0, 0xc00);
    ++*references;
}
