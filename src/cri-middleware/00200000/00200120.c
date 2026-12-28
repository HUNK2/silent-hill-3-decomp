/* Position the output stream according to the input stream state. */
typedef struct {
    unsigned char opaque0[4];
    void *input;
    void *output;
    unsigned char opaque1[0x60];
    signed char active;
} Context;

extern int adxsjd_get_loop_start_byte(void *);
extern void adxsjd_set_trap_num_samples(void *, int);
extern void adxstm_set_end_sector(void *, int);
extern int adxstm_seek(void *, int);

void adxt_seek_loop_start(Context *context)
{
    void *output = context->output;
    int position = adxsjd_get_loop_start_byte(context->input);
    if (!context->active) {
        adxsjd_set_trap_num_samples(context->input, -1);
        adxstm_set_end_sector(context->output, 0x7fffffff);
    } else {
        adxstm_seek(output, position / 2048);
    }
}
