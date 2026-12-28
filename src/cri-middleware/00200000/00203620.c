/* File-device operation slots and diagnostic prototypes inferred from callers. */
typedef struct {
    void (*reserved0[5])(void);
    void (*close)(void *);
    void (*reserved6[5])(void);
    int (*status)(void *);
    void (*reserved12[12])(void);
    int (*control)(void *, int, void *, void *);
} Ops;
extern void cvfs_split_path(char *, char *, char *);
extern Ops *cvfs_resolve_device(char *, char *, char *);

unsigned long long cvfs_get_file_size64(char *input)
{
    char device[304], path[304];
    Ops *ops;
    unsigned long long result = 0;
    unsigned high;
    cvfs_split_path(device, path, input);
    /* Input names an operation table registered with cvFs. */
    ops = cvfs_resolve_device(device, path, input);
    if (ops->control) {
        high = (unsigned)ops->control(input, 202, path, 0);
        result = ((unsigned long long)high << 32) + (unsigned)ops->control(input, 203, path, 0);
    }
    return result;
}

