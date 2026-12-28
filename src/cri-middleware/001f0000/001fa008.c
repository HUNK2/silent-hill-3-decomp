/* Field types and callback signatures are inferred from register use. */
extern void adxf_exec_server(void);

int adxt_run_adxf_server(void)
{
    adxf_exec_server();
    return 0;
}
