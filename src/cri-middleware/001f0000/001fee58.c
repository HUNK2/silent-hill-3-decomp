/* Store a channel setting and notify the live stream when the index is active. */
typedef struct {
    char prefix[3];
    signed char channelCount;
    char opaque[8];
    void *stream;
    char reserved[0x32];
    short firstSetting;
} Context;
extern const char D_003c10e8[], D_003c1118[];
extern void cri_error_report(const char *);
extern void adxrna_set_pan(void *, int, int);

void ADXT_SetOutPan(Context *context, int channel, int setting)
{
    unsigned int offset = (unsigned int)channel * sizeof(short);
    unsigned int address = offset + (unsigned int)context;
    if (!context) {
        cri_error_report(D_003c10e8);
        return;
    }
    *(short *)(address + 0x42) = (short)setting;
    if (channel < context->channelCount)
        adxrna_set_pan(context->stream, channel, setting);
    else
        cri_error_report(D_003c1118);
}
