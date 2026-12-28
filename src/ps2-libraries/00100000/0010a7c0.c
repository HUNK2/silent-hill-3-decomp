/* Field types and callback signatures are inferred from register use. */
extern int D_0034ac3c;
extern int D_003ce444;
extern int D_003ce448;
extern void scecd_add_power_off_handler(void);
extern int DIntr(void);
extern int EIntr(void);

int sceCdPOffCallback(int arg0, int arg1)
{
    int value0;
    int result3;
    int value5;

    value0 = D_0034ac3c;
    if (value0 < 0) {
        scecd_add_power_off_handler();
    }
    result3 = DIntr();
    value5 = D_003ce444;
    D_003ce448 = arg1;
    D_003ce444 = arg0;
    if (result3 != 0) {
        EIntr();
    }
    return value5;
}
