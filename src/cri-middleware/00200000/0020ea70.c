/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_00387a2c[];
extern unsigned char D_01f20908[];
extern int svm_reset(void);
extern int memset(int, int, int);

void svm_finish(void)
{
    (*(int *)(D_00387a2c)) = (*(int *)(D_00387a2c)) + -1;
    if ((*(int *)(D_00387a2c)) == 0) {
        svm_reset();
        memset((int)D_01f20908,0,8);
        return;
    }
}
