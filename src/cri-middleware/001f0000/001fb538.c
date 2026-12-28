/* Field types and callback signatures are inferred from register use. */
extern int svm_exec_type4_servers(void);

int adxm_run_main_server(void)
{
    return svm_exec_type4_servers();
}
