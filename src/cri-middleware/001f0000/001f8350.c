extern int D_0036c69c, D_0036cf48, D_0036cf54;
extern int D_0036ce20, D_0036cf4c, D_0036cf50;
extern volatile int D_0036c698;
extern unsigned char D_0036c6a0[0x380], D_0036ca20[0x400];
extern unsigned char D_0036ce28[0x100], D_0036cf28[0x20];

extern void *memset(void *, int, unsigned);

void adxf_init(void)
{
    int users = D_0036c69c;
    (void)D_0036c698;
    if (users == 0) {
        memset(D_0036c6a0, 0, sizeof(D_0036c6a0));
        memset(D_0036ca20, 0, sizeof(D_0036ca20));
        memset(D_0036ce28, 255, sizeof(D_0036ce28));
        memset(D_0036cf28, 0, sizeof(D_0036cf28));
        D_0036cf48 = 0;
        D_0036ce20 = 0;
        D_0036cf4c = 0;
        D_0036cf50 = 0;
        D_0036cf54 = -1;
    }
    ++D_0036c69c;
}
