/* SH3_RODATA 0x003c1760 */
/* Declared int although no value is returned. The original keeps ordinary
   calls before the epilogue, and the known caller ignores the result. */
typedef struct {
    char reserved[2];
    signed char kind;
    void *stream;
    void *child;
} Context;

extern int ADXT_GetStat(Context *);
extern signed char adxstm_get_status(void *);
extern void adxsjd_notify_input_end(void *);

int adxt_notify_input_end(Context *context)
{
    if (context->child && ADXT_GetStat(context)) {
        switch (context->kind) {
        case 0:
        case 1:
            if (adxstm_get_status(context->child) == 3)
                adxsjd_notify_input_end(context->stream);
            break;
        case 2:
            adxsjd_notify_input_end(context->stream);
            break;
        case 3:
        case 4:
            break;
        }
    }
}
