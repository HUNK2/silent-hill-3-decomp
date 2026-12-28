/* This RPC exchanges a count and up to 128 bytes of payload. */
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
extern const char D_003bc3f0[];
extern int sceSifCallRpc(void *, unsigned, int, void *, int, void *, int,
                        void (*)(void *), void *);
extern int dbc_print_message(const char *, ...);

int sceDbcReceiveData(int first, int second, int *count, unsigned char *output)
{
    RpcBuffer *buffer = &D_003d32c0;
    int i;
    int result;
    D_003d32c0.first = first;
    buffer->second = second;
    buffer->count = *count;
    if (sceSifCallRpc(D_003d3248, 0x8000091au, 0,
                    buffer, 0x400, buffer, 0x400, 0, 0) < 0) {
        dbc_print_message(D_003bc3f0);
        return 0;
    }
    result = buffer->result;
    if (result >= 0) {
        *count = buffer->count;
        i = 0;
        if (i < buffer->count) {
            do {
                output[i] = buffer->bytes[i];
                ++i;
            } while (i < buffer->count);
            result = buffer->result;
        } else {
            /* Read the status directly from the shared reply. */
            result = *(volatile int *)&buffer->result;
        }
    }
    return result;
}







