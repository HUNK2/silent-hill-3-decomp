/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int D_0036b8e0;
extern unsigned char D_003bfda0[];
extern int cri_key_init(void);
extern int cri_key_generate(int, int, int, int, int);

int cri_key_generate_default(int arg0,int arg1,int arg2)
{
    if (D_0036b8e0 == 0) {
        cri_key_init();
    }
    cri_key_generate((int)D_003bfda0,6,arg0,arg1,arg2);
    return 0;
}
