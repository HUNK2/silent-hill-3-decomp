/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_0037e930[];
extern unsigned char D_0037e91c[];
extern unsigned char D_003812c0[];
extern unsigned char D_0037e938[];
extern int iopheap_free_alias(void *);
extern int dtx_destroy(void *);
extern int ps2rna_finish_psj(void);
extern int dtx_finish(void);
extern int sjx_finish(void);
extern int sjrmt_finish(void);

void ps2rna_finish(void)
{
    (*(int *)(D_0037e930)) = (*(int *)(D_0037e930)) + -1;
    if ((*(int *)(D_0037e930)) == 0) {
        iopheap_free_alias((*(int *)(D_0037e91c)));
        (*(int *)(D_0037e91c)) = 0;
        dtx_destroy((*(int *)(D_003812c0)));
        (*(int *)(D_003812c0)) = 0;
        iopheap_free_alias((*(int *)(D_0037e938)));
        (*(int *)(D_0037e938)) = 0;
        ps2rna_finish_psj();
        dtx_finish();
        sjx_finish();
        sjrmt_finish();
        return;
    }
}
