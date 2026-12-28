typedef struct {
    char reserved;
    signed char kind;
    char active;
} Handle;

extern int adxf_start_read(Handle *, int, void *);
extern int cri_error_report(const char *);
extern const char D_003c0108[], D_003c0130[], D_003c0160[];

int ADXF_ReadSj32(Handle *handle, int offset, void *buffer)
{
    int result;
    if (!handle) {
        cri_error_report(D_003c0108);
        return -3;
    }
    if (offset < 0) {
        cri_error_report(D_003c0130);
        return -3;
    }
    if (!buffer) {
        cri_error_report(D_003c0160);
        return -3;
    }
    if (handle->kind == 2)
        return 0;
    result = adxf_start_read(handle, offset, buffer);
    handle->active = 1;
    return result;
}

