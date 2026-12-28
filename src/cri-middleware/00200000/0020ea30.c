/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_00387a2c[];
extern int svm_reset(void);

void svm_init(void)
{
    if ((*(int *)(D_00387a2c)) == 0) {
        svm_reset();
    }
    (*(int *)(D_00387a2c)) = (*(int *)(D_00387a2c)) + 1;
}
