/* Shared nesting counter; volatility is provisional because the target reloads after writing. */
extern volatile int D_00381ba0;
extern void svm_unlock(void);
void sj_unlock(void)
{
    --D_00381ba0;
    if (D_00381ba0 == 0) svm_unlock();
}
