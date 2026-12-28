/* The shared area has separate 128-byte input and output regions. */
typedef struct {
    int first;
    int second;
    int input_count;
    int output_count;
    unsigned char input[128];
    unsigned char output[128];
    int result;
    unsigned char reserved[0x2ec];
} RpcBuffer;
extern RpcBuffer D_003d32c0;
extern unsigned char D_003d3248[];
extern const char D_003bc390[];
extern int sceSifCallRpc(void *, unsigned, int, void *, int, void *, int,
                        void (*)(void *), void *);
extern int dbc_print_message(const char *, ...);

int sceDbcSRData(int first, int second, int *input_count,
                  const unsigned char *input, int *output_count,
                  unsigned char *output)
{
    RpcBuffer *buffer = &D_003d32c0;
    int i;
    int result;

    D_003d32c0.first = first;
    buffer->second = second;
    buffer->input_count = *input_count;
    buffer->output_count = *output_count;
    for (i = 0; i < *input_count; ++i)
        buffer->input[i] = input[i];

    if (sceSifCallRpc(D_003d3248, 0x80000918u, 0,
                    &D_003d32c0, 0x400, &D_003d32c0, 0x400, 0, 0) < 0) {
        dbc_print_message(D_003bc390);
        return 0;
    }
    result = buffer->result;
    if (result >= 0) {
        *input_count = buffer->input_count;
        *output_count = buffer->output_count;
        if (buffer->output_count > 0) {
            i = 0;
            do {
                output[i] = buffer->output[i];
                ++i;
            } while (i < buffer->output_count);
            result = buffer->result;
        } else {
            result = *(volatile int *)&buffer->result;
        }
    }
    return result;
}


