typedef union {
    unsigned char byte;
    unsigned short half;
    unsigned word;
} Value;

typedef struct {
    unsigned selector, width_code;
    Value value;
    char reserved[20];
} Request;

extern Request D_003ccd80;
extern unsigned char D_003ccf80[];
extern int loadfile_init(void);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);

int loadfile_set_iop_value(unsigned selector, const void *input, unsigned width_code)
{
    if (loadfile_init() < 0)
        return -65536;
    D_003ccd80.selector = selector;
    D_003ccd80.width_code = width_code;
    if (width_code == 0)
        D_003ccd80.value.byte = *(const unsigned char *)input;
    else if (width_code == 1)
        D_003ccd80.value.half = *(const unsigned short *)input;
    else if (width_code == 2)
        D_003ccd80.value.word = *(const unsigned *)input;
    else
        return -65538;
    if (sceSifCallRpc(D_003ccf80, 2, 0, &D_003ccd80, sizeof(Request),
                        &D_003ccd80, 16, 0, 0) < 0)
        return -65537;
    return 0;
}
