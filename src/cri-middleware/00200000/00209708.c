/* Descriptor layout is provisional. The limit itself is an allowed value. */
typedef struct {
    int reserved[5];
    int current;
    int limit;
} Descriptor;

extern const char D_003c3278[], D_003c3310[];
extern void lsc_report_error(const char *, ...);

void lsc_set_min_buffer_bytes(Descriptor *descriptor, int value)
{
    if (!descriptor) {
        lsc_report_error(D_003c3278);
        return;
    }
    if (value < 0 || value > descriptor->limit) {
        lsc_report_error(D_003c3310, value);
        return;
    }
    descriptor->current = value;
}
