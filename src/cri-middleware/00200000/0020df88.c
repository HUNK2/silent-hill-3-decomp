/* Pool record and RPC fields are provisional. */
typedef struct {
    signed char active;
    unsigned char reserved[3];
    int first, second, third;
    int handle;
} Entry;

typedef struct {
    int first, second, third;
    Entry *entry;
} Request;

extern Entry D_00386ed0[32];
extern const char D_003c3d68[];
extern void *memset(void *, int, unsigned int);
extern int dtx_call_server(int, void *, int, void *, int);
extern void debug_printf(const char *, ...);

Entry *sjx_create(int first, int second, int third)
{
    int index, handle;
    Entry *entry;
    Request request;
    for (index = 0; index < 32; ++index) {
        entry = &D_00386ed0[index];
        if (entry->active == 0)
            break;
    }
    if (index == 32)
        return 0;

    memset(entry, 0, sizeof(*entry));
    entry->first = first;
    entry->third = third;
    entry->second = second;
    request.first = first;
    request.second = second;
    request.third = third;
    request.entry = entry;
    handle = dtx_call_server(0, &request, 4, &request, 1);
    entry->handle = handle;
    if (handle == 0) {
        debug_printf(D_003c3d68);
        return 0;
    }
    entry->active = 1;
    return entry;
}
