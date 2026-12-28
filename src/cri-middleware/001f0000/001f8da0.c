typedef struct {
    int reserved0;
    void *file;
    int reserved1;
    int sectors;
    int size;
} Stream;

extern void *adxstm_open_fname_ex(const char *, int, int);
extern int adxstm_get_file_size(void *);
extern int cri_error_report(const char *);
extern const char D_003c0080[], D_003c00b8[];

int adxf_open_file_to_handle(Stream *stream, const char *path, int mode)
{
    void *file;
    int size;
    if (!path) {
        cri_error_report(D_003c0080);
        return -1;
    }
    file = adxstm_open_fname_ex(path, mode, 0);
    if (!file) {
        cri_error_report(D_003c00b8);
        return -1;
    }
    stream->file = file;
    size = adxstm_get_file_size(file);
    stream->size = size;
    stream->sectors = (size + 2047) / 2048;
    return 0;
}

