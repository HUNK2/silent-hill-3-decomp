/* Field types and callback signatures are inferred from register use. */
extern void svm_unlock(void);

void adxps2_unlock_svm(void)
{
    svm_unlock();
}
