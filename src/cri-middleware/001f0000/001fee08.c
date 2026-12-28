typedef struct {
    unsigned char reserved;
    signed char state;
    unsigned short unused;
    void *handle;
} Request;

extern char D_003c10b8[];
extern void cri_error_report(const char *, ...);
extern int adxsjd_get_bits_per_sample(void *);

int ADXT_GetFmtBps(Request *request)
{
    if (!request) {
        cri_error_report(D_003c10b8);
        return -1;
    }
    if (request->state >= 2)
        return adxsjd_get_bits_per_sample(request->handle);
    return 0;
}



