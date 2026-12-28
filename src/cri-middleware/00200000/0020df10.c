/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_00386ebc[];
extern unsigned char D_00387150[];
extern unsigned char D_00386ec4[];
extern int dtx_destroy(void *);
extern int iopheap_free_alias(void *);
extern int dtx_finish(void);

void sjx_finish(void)
{
    (*(int *)(D_00386ebc)) = (*(int *)(D_00386ebc)) + -1;
    if ((*(int *)(D_00386ebc)) == 0) {
        dtx_destroy((*(int *)(D_00387150)));
        (*(int *)(D_00387150)) = 0;
        if ((*(int *)(D_00386ec4)) != 0) {
            iopheap_free_alias((*(int *)(D_00386ec4)));
            (*(int *)(D_00386ec4)) = 0;
        }
        dtx_finish();
        return;
    }
}
