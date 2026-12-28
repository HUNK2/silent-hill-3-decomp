/* Device registry layout and method signatures inferred from cvFs diagnostics. */
typedef struct Ops Ops;
typedef Ops *(*Create)(void);
extern void cvfs_report_error(const char *, ...);
struct Ops {
    void (*reserved0)(void);
    void (*init)(void (*)(void *, const char *), void *);
    void (*reserved2[2])(void);
    void *(*open)(char *, int, int);
};
extern char D_003c17d8[], D_003c1800[], D_003c1828[];
extern volatile int D_003785e8;
extern Ops *cvfs_register_device(char *, Create);
extern void cvfs_call_error_callback(void *, const char *);

void cvFsAddDev(char *name, Create create)
{
    Ops *ops;
    (void)D_003785e8;
    if (!name) {
        cvfs_report_error(D_003c17d8);
        return;
    }
    if (!create) {
        cvfs_report_error(D_003c1800);
        return;
    }
    ops = cvfs_register_device(name, create);
    if (!ops) {
        cvfs_report_error(D_003c1828);
        return;
    }
    if (ops->init)
        ops->init(cvfs_call_error_callback, 0);
}

