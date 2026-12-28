/* Field types and callback signatures are inferred from register use. */
extern void svm_exec_type2_servers(void);

void adxm_exec_vsync_server(void)
{
    svm_exec_type2_servers();
}
