/* Field types and callback signatures are inferred from register use. */
extern int sceSifGetReg(int);
extern void tty_reset_open_flag(void);

int sceSifSyncIop(void)
{
    int result0;

    result0 = sceSifGetReg(4);
    if ((result0 & 0x40000) != 0) {
        tty_reset_open_flag();
        return 1;
    }
    return 0;
}
