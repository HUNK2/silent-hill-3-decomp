/* Shared nesting counter; volatility remains provisional. */
extern volatile int D_00381ba0;
extern void svm_lock(void);
void sj_lock(void)
{
    if (!D_00381ba0) svm_lock();
    ++D_00381ba0;
}
