/* Device registry layout and method signatures inferred from cvFs diagnostics. */
typedef struct Ops Ops;
extern void cvfs_report_error(const char *, ...);
struct Ops {
    void (*reserved0)(void);
    void (*init)(void (*)(void *, const char *), void *);
    void (*reserved2[2])(void);
    void *(*open)(char *, int, int);
};
typedef struct { Ops *ops; void *context; } Handle;
extern void cvfs_split_path(char *, char *, const char *);
extern Ops *cvfs_resolve_device(char *, char *, const char *);
extern Handle *cvfs_alloc_handle(void);
extern void cvfs_free_handle(Handle *);
extern char D_003c18c8[], D_003c18e8[], D_003c1930[], D_003c1950[], D_003c1968[];

Handle *cvFsOpen(const char *input, int mode, int flags)
{
    char device[304], path[304];
    Handle *h;
    if (!input) {
        cvfs_report_error(D_003c18c8);
        return 0;
    }
    cvfs_split_path(device, path, input);
    if (!*path) {
        cvfs_report_error(D_003c18c8);
        return 0;
    }
    h = cvfs_alloc_handle();
    if (!h) {
        cvfs_report_error(D_003c18e8);
        return 0;
    }
    h->ops = cvfs_resolve_device(device, path, input);
    if (!h->ops) {
        cvfs_free_handle(h);
        cvfs_report_error(D_003c1930);
        return 0;
    }
    if (h->ops->open)
        h->context = h->ops->open(path, mode, flags);
    else {
        cvfs_free_handle(h);
        cvfs_report_error(D_003c1950);
        return 0;
    }
    if (!h->context) {
        cvfs_free_handle(h);
        cvfs_report_error(D_003c1968);
        return 0;
    }
    return h;
}

