/* Descriptor and resource field names are provisional. */
typedef struct Resource Resource;
typedef struct {
    signed char tag, state, ownsTransfer;
    unsigned char reserved[37];
    Resource *handle;
    int position;
    int unknown;
    int request;
} Descriptor;

extern const char D_003c3278[];
extern void lsc_report_error(const char *, ...);
extern void adxstm_stop(Resource *), adxstm_close(Resource *);
extern void lsc_reset_entry(Descriptor *);

void lsc_stop(Descriptor *descriptor)
{
    Resource *handle;
    if (descriptor == 0) {
        lsc_report_error(D_003c3278);
        return;
    }
    if (descriptor->state == 0)
        return;

    handle = descriptor->handle;
    descriptor->state = 0;
    if (handle != 0) {
        if (descriptor->ownsTransfer == 1) {
            adxstm_stop(handle);
            descriptor->ownsTransfer = 0;
        }
        adxstm_close(descriptor->handle);
        descriptor->handle = 0;
    }
    descriptor->position = 0;
    lsc_reset_entry(descriptor);
    descriptor->request = 0;
}
