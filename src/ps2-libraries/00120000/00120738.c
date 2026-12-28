/* Decode the signed 11-bit timing value when the mode is present. */
typedef union {
    unsigned raw;
    struct {
        unsigned reserved : 13;
        unsigned mode : 3;
        unsigned padding : 5;
        signed int timing : 11;
    } bits;
} Status;

typedef struct { short timing; unsigned char other[6]; } CachedStatus;
extern CachedStatus D_0034d100;
extern int scf_is_rom_type_t(void);
extern void GetOsdConfigParam(Status *);

int sceScfGetTimeZone(void)
{
    Status state;
    int result;

    if (scf_is_rom_type_t()) {
        result = D_0034d100.timing;
    } else {
        GetOsdConfigParam(&state);
        result = state.bits.timing;
        if (!state.bits.mode)
            result = 0x21c;
    }
    return result;
}
