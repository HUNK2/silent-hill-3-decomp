/* SH3_RODATA 0x003c25c0 */
/* Request and counters describe the active disc read. Field meanings are provisional. */
typedef struct {
    signed char active, operation, state, reserved;
    int stopPending;
    unsigned int sector, sectors;
    void *destination;
    unsigned char readMode[32];
    int result;
} Request;

extern volatile int D_0037864c, D_00378650, D_00378654;
extern const char D_003c2598[];
extern void srd_set_trace_code(int), debug_printf(const char *, ...);
extern int sceCdBreak(void), sceCdSync(int), srd_check_drive_error(Request *);
extern int sceCdRead(unsigned int, unsigned int, void *, const void *);

void srd_exec_dvd(Request *request)
{
    if (request->stopPending == 1) {
        int ready;

        switch (request->state) {
        case 2:
            srd_set_trace_code(0x640);
            ready = sceCdBreak();
            srd_set_trace_code(0x641);
            if (ready == 0) {
                debug_printf(D_003c2598, D_0037864c);
            }
            srd_set_trace_code(0x6a4);
            sceCdSync(0);
            srd_set_trace_code(0x6a5);
            request->state = 0;
            D_00378654++;
            break;
        case 1:
        case 3:
        case 9:
            request->state = 0;
            break;
        case 0:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            break;
        }
        request->stopPending = 0;
    }

    if (request->state == 1) {
        int result;

        srd_set_trace_code(0x708);
        result = sceCdRead(request->sector, request->sectors, request->destination, request->readMode);
        srd_set_trace_code(0x709);
        if (result == 1) {
            D_00378650++;
            request->state = 2;
        } else {
            request->state = 9;
            request->result = -1;
        }
    }

    if (request->state == 2) {
        int result;
        int status;

        srd_set_trace_code(0x76c);
        result = sceCdSync(1);
        srd_set_trace_code(0x76d);
        status = srd_check_drive_error(request);
        if (result == 0) {
            if (status == 1) {
                request->state = 9;
            } else {
                request->state = 3;
            }
            D_00378654++;
        }
    }
}
