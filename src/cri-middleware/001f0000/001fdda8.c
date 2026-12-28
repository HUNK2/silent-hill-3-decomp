typedef struct Stats Stats;
typedef struct {
    char reserved[0x24];
    int (*count)(Stats *, int);
} StatsOps;
struct Stats {
    StatsOps *ops;
};

typedef struct {
    char reserved0;
    signed char status;
    char reserved1[0xa];
    void *stream;
} Context;

extern int ps2rna_get_remote_sj(void *, int);
extern Stats *ps2rna_get_local_sj(void *, int);
extern int sjrmt_get_num_data(int, int);
extern void debug_printf(const char *, ...);
extern const char D_003c0ea8[], D_003c0ec8[], D_003c0ee8[];

void adxt_print_buffer_stats(Context *context)
{
    void *stream = context->stream;
    int iop;
    Stats *stats;
    int count0, count1;
    int iop0, iop1;

    iop = ps2rna_get_remote_sj(stream, 0);
    stats = ps2rna_get_local_sj(stream, 0);
    count1 = stats->ops->count(stats, 1);
    count0 = stats->ops->count(stats, 0);
    iop1 = sjrmt_get_num_data(iop, 1);
    iop0 = sjrmt_get_num_data(iop, 0);
    debug_printf(D_003c0ea8, count1, count0, count1 + count0);
    debug_printf(D_003c0ec8, iop1, iop0, iop1 + iop0);
    debug_printf(D_003c0ee8, context->status, count1 + count0 + iop1 + iop0);
}
