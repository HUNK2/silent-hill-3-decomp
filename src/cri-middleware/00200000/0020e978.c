/* Field types and callback signatures are inferred from register use. */
extern int svm_exec_server_type(int);

int svm_exec_type6_servers(void)
{
    return svm_exec_server_type(6);
}
