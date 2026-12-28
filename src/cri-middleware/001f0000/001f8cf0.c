typedef struct { signed char active; unsigned char fields[55]; } Entry;
extern Entry D_0036c6a0[16];

Entry *adxf_find_free_handle(void)
{
    Entry *entry;
    Entry *result = 0;
    int index;
    for (index = 0; index < 16; ++index) {
        entry = &D_0036c6a0[index];
        if (entry->active == 0) {
            result = entry;
            break;
        }
    }
    return result;
}
