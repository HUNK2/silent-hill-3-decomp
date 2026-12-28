/* Field types and callback signatures are inferred from register use. */
extern void svm_lock(void);

void adxps2_lock_svm(void)
{
    svm_lock();
}
