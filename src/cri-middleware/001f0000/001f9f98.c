/* Field types and callback signatures are inferred from register use. */
extern void lsc_exec_server(void);

int adxt_run_lsc_server(void)
{
    lsc_exec_server();
    return 0;
}
