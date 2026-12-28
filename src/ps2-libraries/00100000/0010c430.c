extern void iWakeupThread(void *);

void mc_delay_alarm_handler(void *request, int event, void *context)
{
    iWakeupThread(context);
    sh3_ee_sync_enable();
}
