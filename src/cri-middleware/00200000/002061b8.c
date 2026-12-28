/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_0037964c[];

void dvci_set_dvd_layer(unsigned arg0)
{
    (*(int *)(D_0037964c)) = (int)arg0;
    if (1 < arg0) {
        (*(int *)(D_0037964c)) = 0;
    }
}
