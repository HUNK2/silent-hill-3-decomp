/* Callback result and opaque context types are provisional. */
typedef struct Owner Owner;
typedef int (*Callback)(Owner *, int *, int);
typedef struct { Callback invoke; int context; } Entry;
typedef struct { unsigned header[3]; Entry entries[1]; } Table;
struct Owner { unsigned char header[0x40]; Table *table; };

int mpeg_dispatch_callback(Owner *owner, int *index)
{
    int result = 0;
    if (owner) {
        Table *table = owner->table;
        if (table) {
            int slot = *index;
            Callback callback = table->entries[slot].invoke;
            if (callback)
                result = callback(owner, index, table->entries[slot].context);
        }
    }
    return result;
}
