/* Submit command 0x22 with a word of input and a word of uncached output. */
extern int D_0034c240, D_0034be00, D_0034ac2c;
extern unsigned char D_0034c648[];
extern int scecd_begin_scmd(int);
extern void sceSifWriteBackDCache(void *, int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);
extern int SignalSema(int);

int sceCdMmode(int input)
{
    int *argument = &D_0034c240;
    int result;
    if (!scecd_begin_scmd(0x22))
        return 0;
    *argument = input;
    sceSifWriteBackDCache(argument, 4);
    if (sceSifCallRpc(D_0034c648, 0x22, 0, argument, 4,
                     &D_0034be00, 4, 0, 0) < 0) {
        SignalSema(D_0034ac2c);
        return 0;
    }
    result = *(int *)((unsigned)&D_0034be00 | 0x20000000u);
    SignalSema(D_0034ac2c);
    return result;
}

