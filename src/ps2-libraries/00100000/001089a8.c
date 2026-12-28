typedef union {
    unsigned char byte;
    unsigned short half;
    unsigned word;
} Reply;

typedef struct {
    Reply value;
    unsigned width_code;
    char reserved[24];
} Request;

extern Request D_003ccd80;
extern unsigned char D_003ccf80[];
extern int loadfile_init(void);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);

int loadfile_get_iop_value(unsigned selector, void *out, unsigned width_code)
{
    if (loadfile_init() < 0)
        return -65536;
    if (width_code >= 3)
        return -65538;
    D_003ccd80.value.word = selector;
    D_003ccd80.width_code = width_code;
    if (sceSifCallRpc(D_003ccf80, 3, 0, &D_003ccd80, sizeof(Request),
                     &D_003ccd80, sizeof(Request), 0, 0) < 0)
        return -65537;
    if (width_code == 0)
        *(unsigned char *)out = D_003ccd80.value.byte;
    else if (width_code == 1)
        *(unsigned short *)out = D_003ccd80.value.half;
    else if (width_code == 2)
        *(unsigned *)out = D_003ccd80.value.word;
    else
        return -65538;
    return 0;
}


