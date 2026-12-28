typedef struct { unsigned status; unsigned char response; } Local;

extern unsigned char D_0034d103;
extern int scf_is_rom_type_t(void);
extern void GetOsdConfigParam(unsigned *);
extern int GetOsdConfigParam2(unsigned char *, int, int);

unsigned sceScfGetDateNotation(void)
{
    Local local;
    unsigned result;
    if (scf_is_rom_type_t()) {
        result = D_0034d103;
    } else {
        unsigned mode;
        GetOsdConfigParam(&local.status);
        mode = (local.status >> 13) & 7;
        if (mode == 0) {
            result = 0;
        } else {
            GetOsdConfigParam2(&local.response, 1, 1);
            result = local.response >> 6;
        }
    }
    return result;
}
