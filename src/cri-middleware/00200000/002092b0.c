/* Descriptor field names are provisional. */
typedef struct {
    signed char tag;
    signed char state;
    unsigned char reserved[34];
    int count;
} Descriptor;

extern const char D_003c3278[];
extern void lsc_report_error(const char *, ...);
extern void lsc_stop(Descriptor *);

void lsc_start(Descriptor *descriptor)
{
    if (descriptor == 0) {
        lsc_report_error(D_003c3278);
        return;
    }
    if (descriptor->state != 0)
        lsc_stop(descriptor);
    if (descriptor->count > 0)
        descriptor->state = 2;
    else
        descriptor->state = 1;
}
