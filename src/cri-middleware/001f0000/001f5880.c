typedef struct {
    char data[0x98];
    short kind;
} Context;

extern void adxb_exec_adx(Context *);
extern void adxb_exec_ahx(void);
extern void adxb_exec_spsd_pcm16(Context *);
extern void adxb_exec_aiff(Context *);
extern void adxb_exec_au(Context *);
extern void adxb_exec_wav(Context *);
extern void adxb_exec_mpeg(Context *);

void adxb_exec_handle(Context *context)
{
    short kind = context->kind;
    if (kind == 0) {
        adxb_exec_adx(context);
        return;
    }
    if (kind == 10) {
        adxb_exec_ahx();
        return;
    }
    if (kind == 2) {
        adxb_exec_spsd_pcm16(context);
        return;
    }
    if (kind == 3) {
        adxb_exec_aiff(context);
        return;
    }
    if (kind == 4) {
        adxb_exec_au(context);
        return;
    }
    if (kind == 1) {
        adxb_exec_wav(context);
        return;
    }
    if (kind != 11)
        return;
    adxb_exec_mpeg(context);
}
