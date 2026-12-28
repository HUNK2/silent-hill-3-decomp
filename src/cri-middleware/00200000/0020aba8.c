typedef struct {
    signed char used;
    char fields[23];
} Entry;

extern int D_0037e900;
extern Entry D_0037e940[];

Entry *ps2rna_alloc_psj(void)
{
    Entry *entry = 0;
    int i;
    for (i = 0; i < D_0037e900; ++i) {
        entry = &D_0037e940[i];
        if (!entry->used)
            break;
    }
    if (i == D_0037e900)
        return 0;
    entry->used = 1;
    return entry;
}
