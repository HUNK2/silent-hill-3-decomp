/* Check the requested value against a selected entry. Record layouts are provisional. */
typedef struct {
    unsigned char opaque[8];
    unsigned char valueBytes[8];
} Entry;
typedef struct {
    unsigned char opaque[5];
    signed char mode;
    unsigned char reserved[0x12];
    Entry *entries[4];
    void (*notify)(void *, int);
    void *callbackContext;
} Context;
typedef union {
    unsigned char bytes[8];
    int words[2];
} Value;



int sj_uni_is_get_chunk(Context *context, unsigned int index, int requested, int *actual)
{
    Entry *entry;
    Value value;
    int stored;
    *actual = 0;
    if (index >= 4) {
        if (context->notify)
            context->notify(context->callbackContext, -3);
        return 0;
    }
    entry = context->entries[index];
    if (!entry)
        return 0;
    __builtin_memcpy(value.bytes, entry->valueBytes, sizeof(value));
    stored = value.words[1];
    *actual = stored;
    if (context->mode == 1)
        { if (!(*actual < requested)) return 1; return 0; }
    return *actual == requested;
}
