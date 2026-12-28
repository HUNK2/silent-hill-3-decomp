typedef struct { signed char active; unsigned char fields[55]; } Entry;
extern Entry D_0037cf68[40];

Entry *mfci_alloc_handle(void)
{
    Entry *entry;
    Entry *result = 0;
    int index;
    for (index = 0; index < 40; ++index) {
        entry = &D_0037cf68[index];
        if (entry->active == 0) {
            result = entry;
            break;
        }
    }
    return result;
}

