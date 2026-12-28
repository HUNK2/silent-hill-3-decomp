/* The resource and descriptor field meanings are provisional. */
typedef struct Object Object;
typedef struct {
    void (*other[3])(Object *);
    void (*release)(Object *);
} Methods;
struct Object { const Methods *methods; };

typedef struct {
    int reserved;
    int remote;
    Object *object;
    void *auxiliary;
    int other[2];
} Entry;

extern Entry D_0037e940[];
extern int D_0037e900, D_0037e90c;
extern signed char D_0037e914;
extern void sjrmt_destroy(int), sjx_destroy(void *), iopheap_free_alias(int);
extern void *memset(void *, int, unsigned int);

void ps2rna_finish_psj(void)
{
    Entry *entry;
    int index = 0;
    if (D_0037e900 > 0) {
        entry = D_0037e940;
        do {
            if (entry->remote != 0)
                sjrmt_destroy(entry->remote);
            if (entry->object != 0)
                entry->object->methods->release(entry->object);
            if (entry->auxiliary != 0)
                sjx_destroy(entry->auxiliary);
            memset(entry, 0, sizeof(*entry));
            ++entry;
            ++index;
        } while (index < D_0037e900);
    }
    if (D_0037e914 == 1) {
        iopheap_free_alias(D_0037e90c);
        D_0037e90c = 0;
        D_0037e914 = 0;
    }
}
