/* Use the cached setting or fetch its device byte when available. */
typedef struct { unsigned status; unsigned char value; } Local;
extern unsigned char D_0034d107;
extern int scf_is_rom_type_t(void);
extern void GetOsdConfigParam(unsigned *);
extern int GetOsdConfigParam2(unsigned char *, int, int);

unsigned sceScfGetTimeNotation(void)
{
    Local local;
    unsigned result;
    if (scf_is_rom_type_t()) {
        result = D_0034d107;
    } else {
        unsigned mode;
        GetOsdConfigParam(&local.status);
        mode = (local.status >> 13) & 7;
        if (mode == 0) {
            result = 0;
        } else {
            GetOsdConfigParam2(&local.value, 1, 1);
            result = (local.value >> 5) & 1;
        }
    }
    return result;
}
