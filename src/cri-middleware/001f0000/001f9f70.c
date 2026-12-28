/* Field types and callback signatures are inferred from register use. */
extern int D_0036f0e0;
extern void adxt_exec_server(void);

void adxt_exec_vsync_server(void)
{
    int value0;

    value0 = D_0036f0e0;
    D_0036f0e0 = (value0 + 1);
    adxt_exec_server();
}
