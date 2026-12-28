typedef struct {
    int unused0;
    void *file;
    int unused1;
    int sectors, bytes;
    char reserved[0x1c];
    void *buffer;
} Stream;

extern int adxf_get_afs_file_range_ex(const char *, int, char *, int *, void **, int *);
extern void *adxstm_open_fname_range(const char *, int, void *, int, int);
extern void cri_error_report(const char *, ...);
extern const char D_003c00e0[];

int adxf_open_afs_to_handle(Stream *stream, const char *name, int index)
{
    char path[256];
    int mode, sectors;
    void *buffer;
    void *file;
    if (adxf_get_afs_file_range_ex(name, index, path, &mode, &buffer, &sectors) < 0)
        return -3;
    stream->buffer = buffer;
    file = adxstm_open_fname_range(path, mode, buffer, sectors, 0);
    stream->file = file;
    if (!file) {
        cri_error_report(D_003c00e0);
        return -1;
    }
    stream->sectors = sectors;
    stream->bytes = sectors * 2048;
    return 0;
}
