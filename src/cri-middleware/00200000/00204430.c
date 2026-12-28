/* Field types and callback signatures are inferred from register use. */
extern void SRD_WaitForExecServer(void);
extern void svm_lock(void);

void srd_wait_and_lock(void)
{
    SRD_WaitForExecServer();
    svm_lock();
}
