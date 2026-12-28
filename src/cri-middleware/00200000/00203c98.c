/* Device and state values are inferred from the SRD routines. */
typedef struct {
    signed char active, device, state;
} SrdStatus;

extern SrdStatus D_003785f8;
extern int D_00378654;
/* The first helper leaves its provisional request argument unused. */
extern void srd_wait_dvd(SrdStatus *);
extern void srd_wait_hst(SrdStatus *);

void srd_wait_request(SrdStatus *request)
{
    int state = request->state;
    if (state != 2)
        return;
    if (D_003785f8.device == 1)
        srd_wait_dvd(request);
    if (D_003785f8.device == state)
        srd_wait_hst(request);
    if (request->state != 9) {
        request->state = 3;
        ++D_00378654;
    }
}
