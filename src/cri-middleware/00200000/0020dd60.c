/* Field types and callback signatures are inferred from register use. */
extern void dtx_exec_server(void);

void sjx_exec_server(void)
{
    dtx_exec_server();
}
