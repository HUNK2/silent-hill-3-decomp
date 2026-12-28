typedef struct {
    char reserved[0x9c];
    unsigned short first, second, third;
} Context;

extern int strlen(const char *);
extern void cri_key_generate(const char *, int, unsigned short *,
    unsigned short *, unsigned short *);

void adxb_set_key_string(Context *context, const char *text)
{
    unsigned short first, second, third;
    int length = strlen(text);
    cri_key_generate(text, length, &first, &second, &third);
    context->first = first;
    context->second = second;
    context->third = third;
}
