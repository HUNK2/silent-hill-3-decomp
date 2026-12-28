typedef struct {
    int first, second;
} Entry;

typedef struct {
    int reserved;
    char active;
    char data[11];
} Slot;

extern Entry D_01f1dee0[40];
extern Slot D_01f1e020[32];
extern unsigned char D_01f1e220[9];
extern int D_003785f4;
extern volatile int D_003785e8;
extern void *memset(void *, int, unsigned);

void cvfs_init(void)
{
    int initialized = D_003785f4;
    (void)D_003785e8;
    if (!initialized) {
        int i;
        for (i = 0; i < 40; ++i) {
            D_01f1dee0[i].first = 0;
            D_01f1dee0[i].second = 0;
        }
        for (i = 31; i >= 0; --i)
            D_01f1e020[i].active = 0;
        memset(D_01f1e220, 0, sizeof(D_01f1e220));
        D_01f1e220[0] = 0;
    }
    ++D_003785f4;
}
