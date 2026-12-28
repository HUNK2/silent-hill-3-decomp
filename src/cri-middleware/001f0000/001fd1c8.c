extern int cvFsGetFileSize(const char *);
extern void *cvFsOpen(const char *, int, int);
extern void *adxstm_alloc_rt_handle(void *, void *, int, int);
extern int adxstm_seek(void *, int);
extern void cri_error_report_pair(const char *, ...);
extern const char D_003c0e60[];

void *adxstm_open_fname_rt(const char *path, int flags)
{
    int size = cvFsGetFileSize(path);
    void *file = cvFsOpen(path, 0, 0);
    void *stream;
    if (!file) {
        cri_error_report_pair(D_003c0e60, path);
        return 0;
    }
    stream = adxstm_alloc_rt_handle(file, 0, size, flags);
    if (stream)
        adxstm_seek(stream, 0);
    return stream;
}
