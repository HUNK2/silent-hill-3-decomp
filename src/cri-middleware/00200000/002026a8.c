extern int D_003785f0;
extern int cvfs_call_error_callback(int *, int, int);

/* SH3_CONTEXT 0x00201700 */
int cvfs_report_error(const char *message)
{
    return cvfs_call_error_callback(&D_003785f0, (int)message, 0);
}

typedef struct {
    char reserved[12];
    int (*operate)(void);
} Device;

typedef struct {
    Device *device;
    char name[12];
} Entry;

extern Entry D_01f1e020[32];
extern void cvfs_copy_default_device(char *);
extern int strlen(const char *);
extern void *memcpy(void *, const void *, unsigned);
extern int strncmp(const char *, const char *, unsigned);
extern const char D_003c1c80[], D_003c1ca8[];

int cvFsGetFreeSize(const char *name)
{
    char path[304];
    int result = 0;
    int length;
    int i;

    if (name == 0 || *name == 0) {
        cvfs_copy_default_device(path);
        if (*path == 0) {
            cvfs_report_error(D_003c1c80);
            return 0;
        }
    } else {
        memcpy(path, name, strlen(name) + 1);
    }
    length = strlen(path);
    if (length <= 0) {
        cvfs_report_error(D_003c1c80);
        return 0;
    }

    for (i = 0; i < 32; i++) {
        if (strncmp(path, D_01f1e020[i].name, length) == 0) {
            if (D_01f1e020[i].device != 0) {
                if (D_01f1e020[i].device->operate != 0) {
                    result = D_01f1e020[i].device->operate();
                }
            } else {
                cvfs_report_error(D_003c1ca8);
                return 0;
            }
        }
    }
    return result;
}
