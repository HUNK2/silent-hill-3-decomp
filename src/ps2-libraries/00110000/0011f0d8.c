typedef struct {
    unsigned char reserved0[0x124];
    unsigned packed0;
    unsigned packed1;
    unsigned char reserved1[8];
    unsigned total0;
    unsigned total1;
    unsigned flag;
    unsigned mode;
    unsigned char reserved2[0x704];
    int active;
} Device;

extern const char D_003bc0b0[];
extern const char D_003bc0d8[];
extern void mpeg_ipu_set_mpeg1(int);
extern unsigned mpeg_get_bits(Device *, int);
extern void mpeg_report_error(Device *, const char *);

void mpeg_parse_sequence_ext(Device *device)
{
    unsigned accepted = 1;
    unsigned header, amount0, field1, field0, mode, code, amount1;

    device->active = accepted;
    mpeg_ipu_set_mpeg1(0);
    header = mpeg_get_bits(device, 28);
    amount0 = (header >> 1) & 0xfff;
    mode = (header >> 17) & 3;
    field1 = (header >> 13) & 3;
    field0 = (header >> 15) & 3;
    device->mode = mode;
    if (mode != accepted)
        mpeg_report_error(device, D_003bc0b0);
    device->flag = (header >> 19) & 1;
    code = header >> 20;
    amount1 = mpeg_get_bits(device, 16) >> 8;
    if (code != 0x48 && code != 0x58 && code != 0x44)
        mpeg_report_error(device, D_003bc0d8);
    device->packed0 = (field0 << 12) | (device->packed0 & 0xfff);
    device->packed1 = (field1 << 12) | (device->packed1 & 0xfff);
    device->total0 += amount0 << 18;
    device->total1 += amount1 << 10;
}

