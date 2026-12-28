/* RPC function 0x35 sends a 48-byte request and reads a result word. */
extern unsigned char D_003ce700[], D_003ce780[];
extern int D_003cfcc0;
extern const char D_003bb4e0[];
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);
extern void kernel_tty_printf(const char *, ...);

int sceMcUdCheckNewCard(void)
{
    if (sceSifCallRpc(D_003ce700, 0x35, 0, D_003ce780, 48,
                     &D_003cfcc0, 4, 0, 0) != 0) {
        kernel_tty_printf(D_003bb4e0);
        return -1;
    }
    return D_003cfcc0;
}
