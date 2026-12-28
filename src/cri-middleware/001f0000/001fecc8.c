typedef struct {
    unsigned char reserved;
    signed char state;
    unsigned short unused;
    void *handle;
} Request;

extern char D_003c0ff8[];
extern void cri_error_report(const char *, ...);
extern int adxsjd_get_total_samples(void *);

int ADXT_GetNumSmpl(Request *request)
{
    if (!request) {
        cri_error_report(D_003c0ff8);
        return -1;
    }
    if (request->state >= 2)
        return adxsjd_get_total_samples(request->handle);
    return 0;
}



