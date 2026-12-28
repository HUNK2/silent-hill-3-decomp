/* Finish attaching a stream. Field names and the configuration type are provisional. */
typedef struct {
    unsigned char reserved0[2];
    unsigned char state;
    unsigned char reserved1[0x95];
    unsigned char attached;
} Stream;

extern const char D_003c0f58[];
extern void cri_error_report(const char *);
extern void ADXT_Stop(void);
extern void cri_lock_enter(void);
extern void adxt_start_sj_core(Stream *, const void *);
extern void cri_lock_leave(void);

void ADXT_StartSj(Stream *stream, const void *configuration)
{
    if (!stream || !configuration) {
        cri_error_report(D_003c0f58);
        return;
    }
    ADXT_Stop();
    cri_lock_enter();
    adxt_start_sj_core(stream, configuration);
    stream->state = 3;
    stream->attached = 1;
    cri_lock_leave();
}
