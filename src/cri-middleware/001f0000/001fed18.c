typedef struct {
    unsigned char reserved;
    signed char state;
    unsigned short unused;
    void *handle;
} Request;

extern char D_003c1028[];
extern void cri_error_report(const char *, ...);
extern int adxsjd_get_sampling_rate(void *);

int ADXT_GetSfreq(Request *request)
{
    if (!request) {
        cri_error_report(D_003c1028);
        return -1;
    }
    if (request->state >= 2)
        return adxsjd_get_sampling_rate(request->handle);
    return 0;
}



