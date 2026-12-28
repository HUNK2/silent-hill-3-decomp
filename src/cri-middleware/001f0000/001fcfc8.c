extern void *cvFsOpen(const char *, int, int);
extern void *adxstm_alloc_handle(void *, void *, int, int);
extern int adxstm_seek(void *, int);
extern void cri_error_report_pair(const char *, ...);
extern const char D_003c0df8[];

void *adxstm_open_fname_range(const char *path, int mode, void *buffer, int sectors,
                   int flags)
{
    void *file = cvFsOpen(path, mode, 0);
    void *stream;
    if (!file) {
        cri_error_report_pair(D_003c0df8, path);
        return 0;
    }
    stream = adxstm_alloc_handle(file, buffer, sectors * 2048, flags);
    if (stream)
        adxstm_seek(stream, 0);
    return stream;
}
