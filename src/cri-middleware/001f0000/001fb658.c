extern volatile int D_0036fbf4; extern int adxm_sleep_thread(void);
int adxm_wait_vsync(void) { D_0036fbf4=1; return adxm_sleep_thread(); }
