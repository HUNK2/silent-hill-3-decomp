/* File-device operation slots and diagnostic prototypes inferred from callers. */
typedef struct {
    void (*reserved0[11])(void);
    int (*status)(void *);
    void (*reserved12[12])(void);
    int (*control)(void *, int, void *, void *);
} Ops;


extern Ops *cvfs_find_device(const char *);

int cvfs_has_volume_support(const char *device)
{
    Ops *ops = cvfs_find_device(device);
    
    if (!ops)
        return 0;
    if (ops->control)
        return ops->control(0, 100, 0, 0);
    return 0;
}

