/* The record payload and table-mask arguments are provisional. */
typedef struct {
    unsigned long long key;
    unsigned long long mask;
    unsigned payload;
    unsigned context;
} Record;
typedef struct {
    unsigned long long value;
    unsigned long long mask;
} KeyTemplate;
typedef struct {
    unsigned char reserved[0x44];
    Record *records;
    int count;
} Table;
typedef struct { unsigned char reserved[0x40]; Table *table; } Owner;

extern KeyTemplate D_0034cf88[];
extern unsigned long long mpeg_make_stream_code(unsigned, unsigned long long);

unsigned sceMpegAddStrCallback(Owner *owner, unsigned kind, unsigned long long value,
                      unsigned payload, unsigned context)
{
    Table *table = owner->table;
    Record *records = table->records;
    unsigned previous = 0;
    unsigned long long key = mpeg_make_stream_code(kind, value);
    int count = table->count;
    int i;
    for (i = 0; i < count; ++i) {
        if (key == records[i].key) {
            previous = records[i].payload;
            break;
        }
    }
    if (i < 64) {
        table->count = count + 1;
        records[i].key = key;
        records[i].context = context;
        records[i].payload = payload;
        records[i].mask = D_0034cf88[kind].mask;
    }
    return previous;
}

