typedef struct Reader Reader;
typedef struct Request Request;
struct Request {
    Request *next;
    int reserved0;
    int flags;
    short reserved1;
    char marker, reserved2;
    char name[256];
    int mode, offset, reserved3;
};

extern Request *D_0036ca20[];
extern int D_0036cf4c, D_0036cf54[], D_0036cf5c;
extern Reader *D_0036cf50;
extern void *D_0036cf58;
extern const char D_003bff18[], D_003bff48[], D_003bff70[], D_003bffa0[];
extern int cri_error_report(const char *, ...);
extern int adxf_ChkPrmPt(unsigned, const void *);
extern void *memset(void *, int, unsigned);
extern Reader *adxf_open_afs(unsigned, int), *adxf_open(const char *, int);
extern int adxf_get_afs_file_range_ex(unsigned, int, char *, int *, int *, int *);
extern char *strncpy(char *, const char *, unsigned);
extern int ADXF_ReadNw(Reader *, int, void *);
extern void adxf_close(Reader *);

int adxf_start_partition_load(unsigned id, unsigned bank, int entry, const char *path,
    int mode, Request *request, void *buffer, int bytes)
{
    int status, offset, length, sectors;
    if (!buffer) {
        cri_error_report(D_003bff18);
        return -3;
    }
    if (bytes <= 0) {
        cri_error_report(D_003bff48);
        return -3;
    }
    status = adxf_ChkPrmPt(id, request);
    if (status < 0)
        return status;
    if (D_0036cf54[0] >= 0) {
        cri_error_report(D_003bff70);
        return -1;
    }
    D_0036cf54[0] = id;
    D_0036cf4c = 0;
    memset(request, 0, sizeof(*request));
    D_0036ca20[id] = request;
    request->next = 0;
    if (!path) {
        if (!(D_0036cf50 = adxf_open_afs(bank, entry))) {
            cri_error_report(D_003bffa0);
            return -1;
        }
        status = adxf_get_afs_file_range_ex(bank, entry, request->name, &mode, &offset, &length);
        if (status < 0)
            return status;
        request->offset = offset;
    } else {
        if (!(D_0036cf50 = adxf_open(path, mode))) {
            cri_error_report(D_003bffa0);
            return -1;
        }
        strncpy(request->name, path, sizeof(request->name));
    }
    request->marker = 0;
    sectors = bytes / 2048;
    request->mode = mode;
    D_0036cf58 = buffer;
    D_0036cf5c = sectors;
    status = ADXF_ReadNw(D_0036cf50, sectors, buffer);
    if (status < 0) {
        adxf_close(D_0036cf50);
        return status;
    }
    request->flags = 0;
    return 0;
}
