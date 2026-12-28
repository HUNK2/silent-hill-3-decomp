/* These three bytes configure disc reads. The separate word selects the read mode. */
typedef struct {
    unsigned char retries, speed, pattern;
} ReadMode;

extern ReadMode D_0037a340;
extern int D_0037a344;

void dvci_set_read_mode(int retries, int speed, int pattern, int mode)
{
    D_0037a344 = mode;
    D_0037a340.retries = retries;
    D_0037a340.speed = speed;
    D_0037a340.pattern = pattern;
}
