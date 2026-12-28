/* Runs the update once at a time; the flag blocks a nested call. */
extern int D_0036fc90;
extern void adxt_exec_server(void), adxf_exec_server(void);

int adxps2_run_server(void)
{
    if (D_0036fc90 == 0) {
        D_0036fc90 = 1;
        adxt_exec_server();
        adxf_exec_server();
        D_0036fc90 = 0;
    }
    return 0;
}
