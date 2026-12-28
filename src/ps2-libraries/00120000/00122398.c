/* The client state and buffer are shared with the RPC receive wrapper. */
typedef struct {
    int first;
    int second;
    int count;
    unsigned char bytes[128];
    int result;
    unsigned char reserved[0x370];
} RpcBuffer;
extern RpcBuffer D_003d32c0;
extern unsigned char D_003d3270[];
extern const char D_003bc3d0[];
extern int sceSifCheckStatRpc(void *);
extern int sceSifCallRpc(void *, unsigned, int, void *, int, void *, int,
                        void (*)(void *), void *);
extern int dbc_print_message(const char *, ...);

int sceDbcSendData2(int first, int second, const int *count,
                  const unsigned char *input)
{
    RpcBuffer *buffer = &D_003d32c0;
    unsigned char *client;
    int i;
    D_003d32c0.first = first;
    buffer->second = second;
    buffer->count = *count;
    for (i = 0; i < *count; ++i)
        buffer->bytes[i] = input[i];

    client = D_003d3270;
    if (sceSifCheckStatRpc(client) == 1)
        return 0;
    if (sceSifCallRpc(client, 0x8000091bu, 1,
                    &D_003d32c0, 0x400, &D_003d32c0, 0x400, 0, 0) < 0) {
        dbc_print_message(D_003bc3d0);
        return 0;
    }
    return 1;
}

