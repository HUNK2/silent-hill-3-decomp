/* File-device control operation. Command meanings are provisional. */
typedef int (*Control)(const char *, int, const char *, void *);

typedef struct {
    void (*reserved[24])(void);
    Control control;
} DeviceOps;

extern DeviceOps *cvfs_find_device(const char *);
extern void cvfs_split_path(char *, char *, const char *);



unsigned long long cvfs_get_file_size_ex64(const char *input, void *argument)
{
    char device[304], path[304];
    DeviceOps *ops = cvfs_find_device(device);
    unsigned int high;
    Control control;
    unsigned long long result;

    if (!ops)
        return 0;
    cvfs_split_path(device, path, input);
    control = ops->control;
    result = 0;
    if (control) {
        high = (unsigned int)control(input, 204, path, argument);
        result = ((unsigned long long)high << 32) +
                 (unsigned int)ops->control(input, 205, path, argument);
    }
    return result;
}
