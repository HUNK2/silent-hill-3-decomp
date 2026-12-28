typedef struct {
    int reserved[2];
    int entries;
} Container;

extern Container *D_0036ca20[256];
extern const char D_003c0478[], D_003c04a0[];
extern void cri_error_report(const char *, ...);

int adxf_check_partition_file_id(unsigned int index, int subIndex)
{
    Container *container;
    if (index >= 256) {
        cri_error_report(D_003c0478);
        return -3;
    }
    container = D_0036ca20[index];
    if (!container) {
        cri_error_report(D_003c0478);
        return -3;
    }
    if (subIndex < 0 || subIndex >= container->entries) {
        cri_error_report(D_003c04a0);
        return -3;
    }
    return 0;
}
