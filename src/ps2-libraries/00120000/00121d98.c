typedef struct {
    int first;
    int second;
    int third;
    int fourth;
    int fifth;
    unsigned char bytes[16];
} Request;

typedef struct {
    Request request;
    int response;
    /* Caller-supplied addresses; pointee types are unknown. */
    void *arg1;
    void *arg2;
    unsigned char reserved[0x3d0];
} RpcBuffer;

extern unsigned char D_003d3248[];
extern RpcBuffer D_003d32c0;
extern char D_003bc2c8[];
extern int sceSifCallRpc(void *, unsigned int, int, void *, int, void *, int,
                        void (*)(void *), void *);
extern int dbc_print_message(const char *, ...);

int sceDbcCreateSocket(const Request *request, void *arg1, void *arg2)
{
    RpcBuffer *buffer = &D_003d32c0;
    int i;
    buffer->arg1 = arg1;
    buffer->arg2 = arg2;
    buffer->request.first = request->first;
    buffer->request.second = request->second;
    buffer->request.third = request->third;
    buffer->request.fourth = request->fourth;
    buffer->request.fifth = request->fifth;
    for (i = 0; i < 16; ++i)
        buffer->request.bytes[i] = request->bytes[i];
    if (sceSifCallRpc(D_003d3248, 0x80000901u, 0, &D_003d32c0, 0x400,
                    &D_003d32c0, 0x400, 0, 0) < 0) {
        dbc_print_message(D_003bc2c8);
        return 0;
    }
    return buffer->response;
}
