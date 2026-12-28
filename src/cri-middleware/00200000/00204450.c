/* Field types and callback signatures are inferred from register use. */
extern void svm_unlock(void);

void srd_unlock(void)
{
    svm_unlock();
}
