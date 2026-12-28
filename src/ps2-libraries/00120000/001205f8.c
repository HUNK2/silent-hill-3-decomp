/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_0034d108[];
extern int scf_read_rom_version(void);

int scf_is_rom_type_t(void)
{
    if ((*(signed char *)D_0034d108) == '\0') {
        scf_read_rom_version();
    }
    return (*(signed char *)(D_0034d108 + 4)) == 'T';
}
