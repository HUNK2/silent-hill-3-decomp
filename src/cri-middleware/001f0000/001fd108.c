extern int cvFsGetFileSize(const char *);
extern int cvFsGetFileSizeEx(const char *, int);
extern void *cvFsOpen(const char *, int, int);
extern void *adxstm_alloc_handle(void *, void *, int, int);
extern int adxstm_seek(void *, int);
extern void cri_error_report_pair(const char *, ...);
extern const char D_003c0e60[];

void *adxstm_open_fname_ex(const char *path, int mode, int flags)
{
    int size;
    void *file, *stream;
    if (mode == 0)
        size = cvFsGetFileSize(path);
    else
        size = cvFsGetFileSizeEx(path, mode);
    file = cvFsOpen(path, mode, 0);
    if (!file) {
        cri_error_report_pair(D_003c0e60, path);
        return 0;
    }
    stream = adxstm_alloc_handle(file, 0, size, flags);
    if (stream)
        adxstm_seek(stream, 0);
    return stream;
}
