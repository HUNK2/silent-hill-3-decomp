typedef struct {
    char reserved0[0xc];
    void *decoder;
    char reserved1[0x62];
    signed char active;
    char reserved2[0x29];
    unsigned timestamp;
    int frame;
} Context;

extern int D_003781c8, D_003781fc, D_0036f0e0;
extern int adxrna_discard_data(void *);
extern void adxt_exec_server(void);
extern void ADXT_GetTime(Context *, int *, int *);

int adxt_discard_samples(Context *context)
{
    int position, rate;
    int status, saved;
    if (!context->active)
        return 0;
    status = adxrna_discard_data(context->decoder);
    adxt_exec_server();
    saved = D_003781c8;
    D_003781c8 = 0;
    ADXT_GetTime(context, &position, &rate);
    D_003781c8 = saved;
    context->timestamp = (unsigned)(((float)position / (float)rate) * D_003781fc);
    context->frame = D_0036f0e0;
    return status;
}
