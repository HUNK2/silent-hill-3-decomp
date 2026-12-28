typedef struct {
    int request;
    int response;
    unsigned char reserved[0x3f8];
} RpcBuffer;

extern unsigned char D_003d3248[];
extern RpcBuffer D_003d32c0;
extern char D_003bc2e8[];
extern int sceSifCallRpc(void *, unsigned int, int, void *, int, void *, int,
                        void (*)(void *), void *);
extern int dbc_print_message(const char *, ...);

int sceDbcDeleteSocket(int request)
{
    D_003d32c0.request = request;
    if (sceSifCallRpc(D_003d3248, 0x80000902u, 0, &D_003d32c0, 0x400,
                    &D_003d32c0, 0x400, 0, 0) < 0) {
        dbc_print_message(D_003bc2e8);
        return 0;
    }
    return D_003d32c0.response;
}
