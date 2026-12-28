void kernel_alarm_start_timer(unsigned int value)
{
    volatile unsigned int *const payload = (volatile unsigned int *)0xb0001820u;
    volatile unsigned int *const control = (volatile unsigned int *)0xb0001810u;

    *payload = value;
    sh3_ee_sync_loads();
    *control = 0x583u;
}
