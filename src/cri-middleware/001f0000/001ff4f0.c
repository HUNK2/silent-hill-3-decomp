typedef struct {
    char reserved0;
    signed char state;
    char reserved1[0xa];
    void *decoder;
    char reserved2[0x62];
    signed char active;
    char reserved3[0x29];
    unsigned timestamp;
    int frame;
} Context;

extern int D_003781c8, D_003781fc, D_0036f0e0;
extern const char D_003c14c0[];
extern void cri_error_report(const char *);
extern void cri_lock_enter(void);
extern void cri_lock_leave(void);
extern void adxrna_set_play_switch(void *, int);
extern void ADXT_GetTime(Context *, int *, int *);

void ADXT_Pause(Context *context, int enabled)
{
    int state;
    if (!context) {
        cri_error_report(D_003c14c0);
        return;
    }
    state = context->state;
    if (enabled != context->active) {
        cri_lock_enter();
        context->active = enabled;
        if (state == 3 || state == 4) {
            int position, rate, saved;
            if (enabled == 1) {
                adxrna_set_play_switch(context->decoder, 0);
            } else {
                adxrna_set_play_switch(context->decoder, 1);
                context->frame = D_0036f0e0;
            }

            saved = D_003781c8;
            D_003781c8 = 0;
            ADXT_GetTime(context, &position, &rate);
            D_003781c8 = saved;
            context->timestamp = (unsigned)(((float)position / (float)rate) * D_003781fc);
        }
        cri_lock_leave();
    }
}
