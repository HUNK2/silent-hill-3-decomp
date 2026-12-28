extern char D_01f1ddc0[];
extern int strlen(const char *);

void cri_number_to_text(int value, char *output, int capacity)
{
    int i;
    int length;
    const char *base;

    for (i = 0; i < 32; ++i) {
        output[i] = value % 10;
        value /= 10;
        if (!value) {
            output[i] = 0;
            break;
        }
    }

    base = D_01f1ddc0;
    length = strlen(base);
    if (length >= capacity - 1)
        length = capacity - 1;
    i = 0;
    if (length > 0) {
        const char *digit = base + length - 1;
        do {
            output[i++] = *digit--;
        } while (i < length);
    }
    output[i] = 0;
}
