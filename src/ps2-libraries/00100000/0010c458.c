/* The alarm callback receives the suspended thread ID in its third slot. */
typedef void (*AlarmHandler)(int, int, int);
extern void mc_delay_alarm_handler(int, int, int);
extern int GetThreadId(void);
extern int SetAlarm(unsigned short, AlarmHandler, int);
extern void SleepThread(void);

void mc_delay_thread(unsigned short interval)
{
    AlarmHandler handler = mc_delay_alarm_handler;
    int id = GetThreadId();
    SetAlarm(interval, handler, id);
    SleepThread();
}


