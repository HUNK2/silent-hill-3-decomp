/* SH3_RODATA 0x003c25f0 */
typedef struct {
    char pad00[2];
    signed char phase;
    char pad03;
    int control;
    char pad08[16];
    void *buffer;
    int pad1c, size, pad24;
    unsigned int sector;
    int pad2c, fd, error;
} Request;

extern volatile int D_00378650, D_00378654;
extern void srd_wait_hst(Request *);
extern void srd_set_trace_code(int);
extern long long sceLseek(int, unsigned int, int);
extern long long sceRead(int, void *, int);
extern int sceIoctl(int, int, int *);

void srd_exec_host(Request *request)
{
    long long result;
    int busy;

    if (request->control == 1) {
        switch (request->phase) {
        case 2:
            srd_wait_hst(request);
            request->phase = 0;
            D_00378654++;
        case 1:
        case 3:
        case 9:
            request->phase = 0;
            break;
        case 0:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            break;
        }
        request->control = 0;
    }
    if (request->phase == 1) {
        srd_set_trace_code(0x7d0);
        result = sceLseek(request->fd, request->sector << 11, 0);
        srd_set_trace_code(0x7d1);
        if (result < 0) {
            request->phase = 9;
            request->error = result;
        }
        srd_set_trace_code(0x834);
        result = sceRead(request->fd, request->buffer, request->size);
        srd_set_trace_code(0x835);
        if (result >= 0) {
            request->phase = 2;
            D_00378650++;
        } else {
            request->phase = 9;
            request->error = result;
        }
    }
    if (request->phase == 2) {
        srd_set_trace_code(0x898);
        if (sceIoctl(request->fd, 1, &busy) < 0) {
            request->phase = 9;
            request->error = -1;
            srd_set_trace_code(0x899);
        } else {
            srd_set_trace_code(0x89a);
            if (busy == 0) {
                request->phase = 3;
                D_00378654++;
            }
        }
    }
}
