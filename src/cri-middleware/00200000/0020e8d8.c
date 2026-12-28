/* Field types and callback signatures are inferred from register use. */
extern void svm_exec_server_type(int);

void svm_exec_type2_servers(void)
{
    svm_exec_server_type(2);
}
