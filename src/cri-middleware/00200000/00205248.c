/* Stop the active request and clear its descriptor. Field names are provisional.
   The state being waited for is held in a long: its 64-bit constant stays separate
   from the 32-bit constant of the first test, as in the original registers. */
typedef struct {
    unsigned char reserved0;
    signed char state;
    unsigned char pending;
    unsigned char reserved1;
    int handle;
    unsigned char opaque[0x3c];
} Request;

extern void dtx_exec_server(void);
extern void dtx_rpc_destroy(int);
extern void *memset(void *, int, unsigned int);

void dtx_destroy(Request *request)
{
    long busy = 1;

    request->pending = 0;
    if (request->state == 1) {
        do {
            dtx_exec_server();
        } while (request->state == busy);
    }
    dtx_rpc_destroy(request->handle);
    memset(request, 0, sizeof(*request));
}
