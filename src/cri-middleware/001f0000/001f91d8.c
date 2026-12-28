/* Stream and command fields are inferred from the SDK calls. */
typedef struct Stream Stream;
typedef struct Device Device;
typedef struct {
    unsigned char reserved, state, spare, issued;
    Stream *stream;
    int unknown, length, next, consumed, current, count, progress;
    int padding[2], hint, base;
} ReadState;

extern signed char adxstm_get_status(Stream *);
extern void adxstm_stop(Stream *);
extern void cri_lock_enter(void), cri_lock_leave(void);
extern void adxstm_set_length_sectors(Stream *, unsigned);
extern void adxstm_set_end_sector(Stream *, int);
extern void adxstm_set_output_sj(Stream *, Device *);
extern void adxstm_set_start_sector(Stream *, int);
extern int adxstm_set_max_read_sectors(Stream *, int);
extern void adxstm_set_read_pause(Stream *, char);
extern int adxstm_start(Stream *);

int adxf_start_read(ReadState *state, int limit, Device *device)
{
    int count, result;
    if (adxstm_get_status(state->stream) != 1)
        adxstm_stop(state->stream);
    cri_lock_enter();
    count = state->length - state->consumed;
    state->progress = 0;
    if (limit < count)
        count = limit;
    state->current = state->base + state->consumed;
    state->count = count;
    if (count == 0) {
        state->state = 3;
        result = 0;
    } else {
        adxstm_set_length_sectors(state->stream, count);
        adxstm_set_end_sector(state->stream, -1);
        adxstm_set_output_sj(state->stream, device);
        adxstm_set_start_sector(state->stream, state->base + state->consumed);
        adxstm_set_max_read_sectors(state->stream, state->hint);
        state->state = 2;
        state->issued = 0;
        adxstm_set_read_pause(state->stream, 0);
        adxstm_start(state->stream);
        result = state->count;
    }
    cri_lock_leave();
    return result;
}
