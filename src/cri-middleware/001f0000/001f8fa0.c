typedef struct Stream Stream;

extern void adxf_log_command(int, int, const void *, int, int);
extern void cri_lock_enter(void);
extern void cri_lock_leave(void);
extern Stream *adxf_alloc_handle(void);
extern int adxf_open_afs_to_handle(Stream *, const char *, int);
extern void adxf_close(Stream *);

Stream *adxf_open_afs(const char *path, int mode)
{
    Stream *stream;
    adxf_log_command(2, 0, path, mode, -1);
    cri_lock_enter();
    stream = adxf_alloc_handle();
    if (stream) {
        int result;
        cri_lock_leave();
        result = adxf_open_afs_to_handle(stream, path, mode);
        cri_lock_enter();
        if (result < 0) {
            adxf_close(stream);
            stream = 0;
        }
    }
    cri_lock_leave();
    adxf_log_command(2, 1, path, mode, -1);
    return stream;
}
