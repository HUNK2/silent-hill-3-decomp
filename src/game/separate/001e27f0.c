extern int adx_mt_run_vsync_server(int);

void adx_vblank_callback(void)
{
    adx_mt_run_vsync_server(0);
    sh3_ee_sync_enable();
}
