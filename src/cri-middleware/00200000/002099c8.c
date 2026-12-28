/* Reference count and descriptor semantics are provisional. */
typedef struct {
    signed char active;
    unsigned char reserved[567];
} Descriptor;

extern int D_0037ab68;
extern Descriptor D_0037ab70[16];
extern void lsc_destroy(Descriptor *);
extern void *memset(void *, int, unsigned int);
extern void lsc_finish_stub(void), lsc_set_error_callback(int, int);

void lsc_finish(void)
{
    Descriptor *descriptor;
    int active, remaining;
    if (--D_0037ab68 != 0)
        return;

    active = 1;
    descriptor = D_0037ab70;
    remaining = 15;
    do {
        if (descriptor->active == active)
            lsc_destroy(descriptor);
        ++descriptor;
        --remaining;
    } while (remaining >= 0);
    memset(D_0037ab70, 0, sizeof(D_0037ab70));
    lsc_finish_stub();
    lsc_set_error_callback(0, 0);
}
