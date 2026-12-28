/* Release a reference and clear the shared buffer after the last release. */
extern int D_0036b8e0;
extern unsigned char D_01f1d5c0[0x800];
extern void *memset(void *, int, unsigned int);

int cri_key_finish(void)
{
    if (--D_0036b8e0 != 0)
        return 0;
    memset(D_01f1d5c0, 0, sizeof(D_01f1d5c0));
    return 0;
}
