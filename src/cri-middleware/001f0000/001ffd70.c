typedef struct {
    int offset;
    int size;
} Entry;

typedef struct {
    int reserved;
    int count;
} Archive;

typedef struct {
    char reserved0[2];
    char sourceType;
    char reserved1[0x95];
    char pending;
} Context;

extern void cri_error_report(const char *);
extern const char D_003c1688[], D_003c16b8[];
extern void ADXT_Stop(Context *);
extern void cri_lock_enter(void);
extern void cri_lock_leave(void);
extern void *sj_mem_create(const void *, int);
extern void adxt_start_sj_core(Context *, void *);

static inline int swap32(int value)
{
    return ((value >> 24) & 0xff) | ((value >> 8) & 0xff00) | ((value << 8) & 0xff0000) | (value << 24);
}

void ADXT_StartMemIdx(Context *context, const Archive *archive, int index)
{
    int count, offset;
    const Entry *entry;
    void *stream;

    if (!context || !archive || index < 0) {
        cri_error_report(D_003c1688);
        return;
    }
    ADXT_Stop(context);
    count = swap32(archive->count);
    if (index >= count || index < 0)
        return;
    cri_lock_enter();
    entry = (const Entry *)archive;
    offset = swap32(entry[index + 1].offset);
    stream = sj_mem_create((const char *)archive + offset, 0x40000000);
    if (stream == 0) {
        cri_lock_leave();
        cri_error_report(D_003c16b8);
        return;
    }
    adxt_start_sj_core(context, stream);
    context->sourceType = 2;
    context->pending = 0;
    cri_lock_leave();
}
