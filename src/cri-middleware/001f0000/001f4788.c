/* Three-part hash through one table of 1024 shorts. Each part starts from its own seed. */
extern int D_0036b8e0;
extern short D_01f1d5c0[1024];
extern void cri_key_init(void);

int cri_key_generate(const signed char *text, int length, short *first, short *second, short *third)
{
    int i;
    int x;
    int y;
    int z;

    if (D_0036b8e0 == 0) {
        cri_key_init();
    }
    *first = 0;
    *second = 0;
    *third = 0;
    if (text == 0 && length <= 0) {
        return 0;
    }

    x = D_01f1d5c0[0x100];
    for (i = 0; i < length; i++) {
        x = D_01f1d5c0[x * D_01f1d5c0[text[i] + 128] % 1024];
    }
    y = D_01f1d5c0[0x200];
    for (i = 0; i < length; i++) {
        y = D_01f1d5c0[y * D_01f1d5c0[text[i] + 128] % 1024];
    }
    z = D_01f1d5c0[0x300];
    for (i = 0; i < length; i++) {
        z = D_01f1d5c0[z * D_01f1d5c0[text[i] + 128] % 1024];
    }

    *first = x;
    *second = y;
    *third = z;
    return 0;
}
