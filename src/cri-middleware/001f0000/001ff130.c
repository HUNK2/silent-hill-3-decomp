typedef struct Stream Stream;
typedef struct {
    char reserved[0x24];
    int (*position)(Stream *, int);
} StreamOps;
struct Stream {
    StreamOps *ops;
};
typedef struct {
    char reserved[0x14];
    Stream *stream;
} Context;

extern int ADXT_GetStat(Context *);
extern int ADXT_GetNumChan(Context *);
extern int ADXT_GetSfreq(Context *);
extern void cri_error_report(const char *, ...);
extern const char D_003c12c8[];

float ADXT_GetIbufRemainTime(Context *context)
{
    float result = 0.0f;
    if (!context) {
        cri_error_report(D_003c12c8);
        return -1.0f;
    }
    if (ADXT_GetStat(context) >= 2) {
        Stream *stream = context->stream;
        if (stream) {
            int position = stream->ops->position(stream, 1);
            int channels = ADXT_GetNumChan(context);
            int rate = ADXT_GetSfreq(context);
            result = (float)((position / (channels * 18)) * 32) / (float)rate;
        }
    }
    return result;
}
