typedef struct {
    unsigned char reserved;
    signed char state;
    unsigned short unused;
    void *handle;
} Request;

extern char D_003c1058[];
extern void cri_error_report(const char *, ...);
extern int adxsjd_get_num_channels(void *);

int ADXT_GetNumChan(Request *request)
{
    if (!request) {
        cri_error_report(D_003c1058);
        return -1;
    }
    if (request->state >= 2)
        return adxsjd_get_num_channels(request->handle);
    return 0;
}



