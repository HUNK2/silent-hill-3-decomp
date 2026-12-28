extern void svm_exec_type1_servers(void), svm_exec_type2_servers(void), svm_exec_type4_servers(void), svm_exec_type5_servers(void), svm_exec_type6_servers(void);

int adxm_exec_all_servers(void)
{
    svm_exec_type1_servers();
    svm_exec_type2_servers();
    svm_exec_type4_servers();
    svm_exec_type5_servers();
    svm_exec_type6_servers();
    return 0;
}
