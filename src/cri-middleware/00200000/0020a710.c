/* Diagnostics identify the stereo and mono voice counts. */
extern const char D_003c36f8[], D_003c3728[], D_003c3758[];
extern int debug_printf(const char *, ...);
extern int D_0037e928, D_0037e92c, D_0037e904, D_0037e908, D_0037e900;

void PS2RNA_SetupVoice(int stereo, int mono)
{
    int voices;

    if (stereo < 0) {
        debug_printf(D_003c36f8, stereo);
        return;
    }
    if (mono < 0) {
        debug_printf(D_003c3728, mono);
        return;
    }
    voices = stereo * 2 + mono;
    if (voices > 32) {
        debug_printf(D_003c3758, 32);
        return;
    }
    D_0037e900 = voices;
    D_0037e928 = stereo;
    D_0037e92c = mono;
    D_0037e904 = voices * 0x4100;
    D_0037e908 = 1;
}
