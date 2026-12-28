/* Provisional timeout counters, dispatch and handle types. */
typedef struct Source Source;
typedef struct { void *methods[9]; int (*query)(Source *,int); } Methods;
struct Source { Methods *ops; };
typedef struct {
    char tag;
    signed char state;
    void *handle, *aux;
    char unknown[8];
    Source *source;
    char fields[32];
    int rate;
    char more[36];
    short error;
    int last;
    short stalled, low;
    char field;
    signed char mode;
    char flags[4];
    signed char paused;
} Stream;
extern int adxsjd_get_status(void *);
extern int adxsjd_get_decoded_samples(void *);
extern int adxstm_get_status(void *);
extern void ADXT_Stop(Stream *);
extern void adxt_restart_playback(Stream *);
static inline int query(Source *src) {
    if (src) return src->ops->query(src,1);
    return 0;
}
void adxt_check_errors(Stream *s)
{
    int state = s->state;
    if (state == 3 && !s->paused && adxsjd_get_status(s->handle) != 3) {
        int now = adxsjd_get_decoded_samples(s->handle);
        if (s->last == now) {
            if (++s->stalled > 5*s->rate) s->error = -2;
        } else s->stalled = 0;
        s->last = now;
        if (s->error) {
            if (s->mode == 1 || s->mode == 2) ADXT_Stop(s);
            if (s->mode) {
                s->error = 0;
                s->stalled = 0;
            }
        }
    } else s->stalled = 0;
    if (state >= 1 && state <= 3 && !s->paused && adxsjd_get_status(s->handle) != 3 &&
        query(s->source) < 64) {
        ++s->low;
        if (state == 3) {
            if (s->low > 5*s->rate) s->error = -1;
        } else if (s->low > 20*s->rate) s->error = -1;
        if (s->error) {
            if (s->mode == 1) ADXT_Stop(s);
            else if (s->mode == 2) adxt_restart_playback(s);
            if (s->mode) {
                s->error = 0;
                s->low = 0;
            }
        }
    } else s->low = 0;
    if (s->aux && adxstm_get_status(s->aux) == 4) {
        if (s->mode == 1) ADXT_Stop(s);
        else if (s->mode == 2) adxt_restart_playback(s);
        if (s->mode) {
            s->error = 0;
            s->low = 0;
        }
    }
}







