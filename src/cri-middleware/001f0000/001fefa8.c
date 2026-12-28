typedef struct {
    char reserved[0x3c];
    short limit, offset;
} Context;

extern const char D_003c1208[];
extern void cri_error_report(const char *);

void ADXT_SetReloadTime(Context *context, int channels, int rate, float time)
{
    int offset;
    int limit;
    if (!context) {
        cri_error_report(D_003c1208);
        return;
    }
    limit = context->limit;
    offset = (int)(time * (float)rate);
    offset /= 32;
    offset *= channels;
    offset = (offset * 18) / 2048;
    if (offset < limit)
        limit = offset;
    context->offset = limit;
}
