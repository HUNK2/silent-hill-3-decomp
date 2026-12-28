/* The fields are packed in the device's little-endian status word. */
typedef struct {
    unsigned reserved1 : 4;
    unsigned fallback : 1;
    unsigned reserved2 : 8;
    unsigned mode : 3;
    unsigned setting : 5;
} Status;

extern unsigned char D_0034d104;
extern int scf_is_rom_type_t(void);
extern int GetOsdConfigParam(Status *);

unsigned sceScfGetLanguage(void)
{
    Status status;
    unsigned result;
    GetOsdConfigParam(&status);
    if (scf_is_rom_type_t()) {
        result = D_0034d104;
    } else {
        GetOsdConfigParam(&status);
        if (status.mode == 0)
            result = status.fallback;
        else
            result = status.setting;
    }
    return result;
}
