/* Stream records and the lookup handle are inferred from the adjacent ring accessors. */
typedef struct Stream Stream;
typedef struct {
    int id;
    const unsigned int *path;
    unsigned int checksum;
    int mode, start, length;
    int active, progress;
} Record;

typedef struct {
    signed char reserved00[2], started;
    unsigned char reserved03[5];
    int device;
    unsigned char reserved0c[8];
    int first, second;
    int reserved1c, start, count;
    Stream *stream;
    int sectors;
    unsigned char reserved30[8];
    Record record[16];
} Control;

extern const char D_003c3368[], D_003c33a8[], D_003c33c8[];
extern void lsc_report_error(const char *, ...);
extern unsigned int strlen(const char *);
extern Stream *ADXSTM_OpenFnameRangeExRt(const char *, int, int, int, int);
extern int adxstm_get_file_size(Stream *);
extern void adxstm_set_reload_sizes(Stream *, int, int);
extern int adxstm_seek(Stream *, int), adxstm_start(Stream *);

/* Sum of the whole words in a file name. */
static inline unsigned int checksumName(const unsigned int *name)
{
    unsigned int words = strlen((const char *)name) / 4;
    unsigned int sum = 0;
    unsigned int i;

    for (i = 0; i < words; i++) {
        sum += name[i];
    }
    return sum;
}

void lsc_exec_wait_entry(Control *control)
{
    Record *record = &control->record[control->start];

    if (control->count > 0) {
        if (control->stream == 0) {
            int size;

            if (checksumName(record->path) != record->checksum) {
                lsc_report_error(D_003c3368, record->path);
                return;
            }
            control->stream = ADXSTM_OpenFnameRangeExRt((const char *)record->path, record->mode,
                                           record->start, record->length, control->device);
            if (control->stream == 0) {
                lsc_report_error(D_003c33a8, record->path);
                return;
            }
            size = adxstm_get_file_size(control->stream);
            control->started = 0;
            control->sectors = (size + 2047) / 2048;
            record->progress = 0;
        }
        if (control->started == 0) {
            adxstm_set_reload_sizes(control->stream, control->first, control->second);
            adxstm_seek(control->stream, 0);
            adxstm_start(control->stream);
            control->started = 1;
        }
        record->active = 1;
    } else if (control->stream != 0) {
        lsc_report_error(D_003c33c8, control->count, control->stream);
        return;
    }
}
