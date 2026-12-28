typedef union {
    unsigned packed;
    unsigned short words[2];
} Prefix;

typedef struct {
    char reserved[0x9c];
    Prefix first;
    short third;
} Context;

extern char D_003bfdf0[];
extern unsigned short D_0036b8ec, D_0036b8ee, D_0036b8f0;
extern int sprintf(char *, const char *, ...);
extern void cri_key_generate(const char *, int, unsigned short *,
    unsigned short *, unsigned short *);

int adxb_select_key(Context *context, unsigned char mode, unsigned char bits,
    unsigned int value, unsigned short *first, unsigned short *second,
    unsigned short *third)
{
    if (mode < 4) {
        *first = 0;
        *second = 0;
        *third = 0;
    } else if (bits >= 16) {
        char text[16];
        sprintf(text, D_003bfdf0, value);
        cri_key_generate(text, 8, first, second, third);
    } else if (bits >= 8) {
        if (!context->first.packed && !context->third) {
            context->first.words[0] = D_0036b8ec;
            context->first.words[1] = D_0036b8ee;
            context->third = D_0036b8f0;
        }
        *first = context->first.words[0];
        *second = context->first.words[1];
        *third = context->third;
    } else {
        *first = 0;
        *second = 0;
        *third = 0;
    }
    return 0;
}
