/* Field types and callback signatures are inferred from register use. */
extern void svm_lock(void);

void mfci_lock(void)
{
    svm_lock();
}
