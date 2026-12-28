/* Field types and callback signatures are inferred from register use. */
extern void adxm_resume_server_threads(void);
extern void adxm_wait_vsync(void);

void adxm_run_servers_wait_vsync(void)
{
    adxm_resume_server_threads();
    adxm_wait_vsync();
}
