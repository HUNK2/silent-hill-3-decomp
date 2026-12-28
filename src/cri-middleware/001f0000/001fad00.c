/* Field types and callback signatures are inferred from register use. */
extern void svm_exec_type1_servers(void);

void adxm_exec_usr_vsync_server(void)
{
    svm_exec_type1_servers();
}
