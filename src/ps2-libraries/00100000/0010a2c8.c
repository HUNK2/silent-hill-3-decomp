extern int iSignalSema(int semaphore);

int scecd_delay_alarm_handler(int unused0, int unused1, int semaphore)
{
    int result = iSignalSema(semaphore);
    sh3_ee_sync_enable();
    return result;
}
