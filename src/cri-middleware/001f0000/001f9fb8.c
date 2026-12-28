extern void adxt_run_decode_server(int), adxt_run_adxf_server(int), adxt_run_lsc_server(int);
int adxt_run_all_servers(void) { adxt_run_decode_server(0); adxt_run_adxf_server(0); adxt_run_lsc_server(0); return 0; }
