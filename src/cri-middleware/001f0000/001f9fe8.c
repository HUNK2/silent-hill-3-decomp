/* Field types and callback signatures are inferred from register use. */
extern void adxt_exec_server(void);

int adxt_run_decode_server(void)
{
    adxt_exec_server();
    return 0;
}
