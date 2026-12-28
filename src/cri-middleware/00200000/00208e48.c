typedef struct { signed char active; unsigned char fields[567]; } Entry;
extern Entry D_0037ab70[16];

Entry *lsc_alloc_object(void)
{
    Entry *entry;
    Entry *result = 0;
    int index;
    for (index = 0; index < 16; ++index) {
        entry = &D_0037ab70[index];
        if (entry->active == 0) {
            result = entry;
            break;
        }
    }
    return result;
}
