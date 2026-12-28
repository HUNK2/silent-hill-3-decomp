typedef struct Source Source;
typedef struct {
    char reserved[0x14];
    void (*close)(Source *);
} SourceOps;
struct Source {
    SourceOps *ops;
};

typedef struct {
    char reserved0[3];
    signed char sourceCount;
    void *decoder, *stream, *mixer;
    char reserved1[4];
    Source *current;
    Source *sources[8];
} Context;

extern void cri_lock_enter(void);
extern void cri_lock_leave(void);
extern void adxrna_set_transfer_switch(void *, int);
extern void adxrna_set_play_switch(void *, int);
extern void adxsjd_stop(void *);
extern void adxstm_stop(void *);
extern int adxstm_seek(void *, int);
extern void adxstm_start(void *);
extern void adxt_start_sj_core(Context *, Source *);

void adxt_restart_playback(Context *context)
{
    int i;
    cri_lock_enter();
    adxrna_set_transfer_switch(context->mixer, 0);
    adxrna_set_play_switch(context->mixer, 0);
    adxsjd_stop(context->decoder);
    cri_lock_leave();
    if (context->stream) {
        adxstm_stop(context->stream);
        context->current->ops->close(context->current);
    }
    cri_lock_enter();
    for (i = 0; i < context->sourceCount; ++i)
        context->sources[i]->ops->close(context->sources[i]);
    if (context->stream) {
        adxstm_seek(context->stream, 0);
        adxstm_start(context->stream);
    }
    adxt_start_sj_core(context, context->current);
    cri_lock_leave();
}
