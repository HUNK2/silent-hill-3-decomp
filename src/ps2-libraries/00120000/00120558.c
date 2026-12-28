/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern unsigned char D_0034d108[];
extern unsigned char D_003bc1d8[];
extern unsigned char D_003bc1e8[];
extern unsigned char D_003bc200[];
extern int sceOpen(int, int, ...);
extern int kernel_tty_printf(int, ...);
extern int sceRead(int, int, int);
extern int sceClose(int);

unsigned char * scf_read_rom_version(void)
{
    int iVar1;
    int iVar2;

    if ((*(signed char *)D_0034d108) == '\0') {
        iVar1 = sceOpen((int)D_003bc1d8,1);
        if (iVar1 == -1) {
            kernel_tty_printf((int)D_003bc1e8);
        }
        iVar2 = sceRead(iVar1,(int)D_0034d108,0xe);
        if (iVar2 == -1) {
            kernel_tty_printf((int)D_003bc200);
        }
        sceClose(iVar1);
    }
    return D_0034d108;
}
