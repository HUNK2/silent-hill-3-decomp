/* Request area and callback parameter types inferred from the SDK caller. */
typedef void (*Callback)(int, int, void *);
typedef struct {
    unsigned index;
    void *context;
    Callback callback;
    unsigned area;
} Request;
extern unsigned char D_003c9460[];
extern int Deci2Call(int, Request *);

int sceDeci2Open(unsigned short index, void *context, Callback callback)
{
    Request request;
    request.index = index;
    request.context = context;
    request.callback = callback;
    request.area = (unsigned)D_003c9460 | 0x20000000u;
    return Deci2Call(1, &request);
}
