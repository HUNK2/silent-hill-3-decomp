/* The alarm callback signals the semaphore ID passed in its third slot. */
typedef struct { int count, max, init, waiting, attr, option; } Semaphore;
typedef void (*AlarmHandler)(int, int, int);
extern void scecd_delay_alarm_handler(int, int, int);
extern int SetAlarm(unsigned short, AlarmHandler, int);
extern int CreateSema(Semaphore *);
extern int WaitSema(int), DeleteSema(int);

void scecd_delay(unsigned short interval)
{
    Semaphore info;
    int id;
    info.max = 1;
    info.init = 0;
    info.option = 0;
    id = CreateSema(&info);
    SetAlarm(interval, scecd_delay_alarm_handler, id);
    WaitSema(id);
    DeleteSema(id);
}
