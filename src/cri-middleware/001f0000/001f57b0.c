typedef struct {
    int reserved, phase, handle;
    unsigned char fields[0x5c];
    int config[3];
    int opaque;
    void (*configure)(int, int *, int *, int *);
    int configArgument;
    void (*finish)(int, int, int);
    int finishArgument;
    unsigned char spare[8];
    int second, first;
} State;

extern int adxdec_get_status(int);
extern void adxb_start_adx_blocks(State *);
extern void adxdec_exec_handle(int);
extern void adxb_end_adx_decode(State *);
extern void adxdec_clear_done(int);

void adxb_exec_adx(State *state)
{
    int phase = state->phase;
    if (phase == 1) {
        if (adxdec_get_status(state->handle) == 0) {
            state->configure(state->configArgument, &state->config[0],
                             &state->config[1], &state->config[2]);
            adxb_start_adx_blocks(state);
            state->phase = 2;
            phase = 2;
        } else {
            phase = state->phase;
        }
    }
    if (phase == 2) {
        int result;
        adxdec_exec_handle(state->handle);
        result = adxdec_get_status(state->handle);
        if (result == 3) {
            adxb_end_adx_decode(state);
            adxdec_clear_done(state->handle);
            state->finish(state->finishArgument, state->first, state->second);
            state->phase = result;
        }
    }
}
