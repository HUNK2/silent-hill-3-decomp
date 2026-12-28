/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_0036b8ec[];
extern unsigned char D_0036b8ee[];
extern unsigned char D_0036b8f0[];
extern int strlen(int);
extern void cri_key_generate(int, int, void *, void *, void *);

void adxb_set_default_key_string(int arg0)
{
    int result0;

    result0 = strlen(arg0);
    cri_key_generate(arg0, result0, D_0036b8ec, D_0036b8ee, D_0036b8f0);
}
