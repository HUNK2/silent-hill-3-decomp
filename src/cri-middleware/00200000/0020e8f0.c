/* Field types and callback signatures are inferred from register use. */
extern void SVM_ExecSvrFuncId(int, int);

void svm_exec_type2_server0(void)
{
    SVM_ExecSvrFuncId(2, 0);
}
