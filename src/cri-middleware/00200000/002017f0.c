typedef struct {
    char reserved[0x14];
    void (*close)(void *);
} Ops;
typedef struct {
    Ops *ops;
    void *context;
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
extern void *memset(void *, int, unsigned);

void cvfs_finish(void)
{
    int i;
    if (--D_003785f4 != 0)
        return;
    for (i = 0; i < 40; ++i) {
        if (D_01f1dee0[i].ops)
            D_01f1dee0[i].ops->close(D_01f1dee0[i].context);
        D_01f1dee0[i].ops = 0;
        D_01f1dee0[i].context = 0;
    }
    for (i = 31; i >= 0; --i)
        D_01f1e020[i].active = 0;
    memset(D_01f1e220, 0, sizeof(D_01f1e220));
    D_01f1e220[0] = 0;
}
