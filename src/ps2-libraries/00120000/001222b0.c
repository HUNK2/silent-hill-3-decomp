/* Field purposes and RPC argument units are provisional. */
typedef struct {
    int first;
    int second;
    int count;
    unsigned char bytes[128];
    int result;
    unsigned char reserved[0x370];
} RpcBuffer;
extern RpcBuffer D_003d32c0;
extern unsigned char D_003d3248[];
extern const char D_003bc3b0[];
extern int sceSifCallRpc(void *, unsigned, int, void *, int, void *, int,
                        void (*)(void *), void *);
extern int dbc_print_message(const char *, ...);

int sceDbcSendData(int first, int second, int *count, const unsigned char *input)
{
    RpcBuffer *buffer = &D_003d32c0;
    int i;
    int result;
    D_003d32c0.first = first;
    buffer->second = second;
    buffer->count = *count;
    for (i = 0; i < *count; ++i)
        buffer->bytes[i] = input[i];

    if (sceSifCallRpc(D_003d3248, 0x80000919u, 0,
                    &D_003d32c0, 0x400, &D_003d32c0, 0x400, 0, 0) < 0) {
        dbc_print_message(D_003bc3b0);
        return 0;
    }
    result = buffer->result;
    if (result >= 0) {
        *count = buffer->count;
        result = buffer->result;
    }
    return result;
}
