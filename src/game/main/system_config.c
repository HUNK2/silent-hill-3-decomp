/* main/system_config: 0x0020ead0 to 0x0020ed90. The grouping is well supported. */

#include "game/main/system_config.h"
#include "game/main/semaphore_thread_wrappers.h"

extern int sceScfGetLanguage(void);
extern void scf_set_devkit_settings(void *);
extern int sceScfGetAspect(void);
extern int sceScfGetSpdif(void);
extern int sceScfGetTimeZone(void);
extern int sceScfGetDateNotation(void);
extern int sceScfGetSummerTime(void);
extern int sceScfGetTimeNotation(void);
extern void sceScfGetLocalTimefromRTC(int);
extern unsigned char system_config_initial_settings[];
extern int system_config_semaphore;

void system_config_init(void)
{
    if (system_config_semaphore == -1) {
        system_config_semaphore = semaphore_create();
        scf_set_devkit_settings(system_config_initial_settings);
    }
}

int system_config_get_aspect(void)
{
    int result;
    semaphore_lock(system_config_semaphore);
    result = sceScfGetAspect();
    semaphore_unlock(system_config_semaphore);
    return result;
}

int system_config_get_date_format(void)
{
    int result;
    semaphore_lock(system_config_semaphore);
    result = sceScfGetDateNotation();
    semaphore_unlock(system_config_semaphore);
    return result;
}

int system_config_get_language(void)
{
    int result;
    semaphore_lock(system_config_semaphore);
    result = sceScfGetLanguage();
    semaphore_unlock(system_config_semaphore);
    return result;
}

void system_config_convert_to_local_time(char *arg0)
{
    semaphore_lock(system_config_semaphore);
    sceScfGetLocalTimefromRTC((int)arg0);
    semaphore_unlock(system_config_semaphore);
}

int system_config_get_spdif(void)
{
    int result;
    semaphore_lock(system_config_semaphore);
    result = sceScfGetSpdif();
    semaphore_unlock(system_config_semaphore);
    return result;
}

int system_config_get_summer_time(void)
{
    int result;
    semaphore_lock(system_config_semaphore);
    result = sceScfGetSummerTime();
    semaphore_unlock(system_config_semaphore);
    return result;
}

int system_config_get_time_format(void)
{
    int result;
    semaphore_lock(system_config_semaphore);
    result = sceScfGetTimeNotation();
    semaphore_unlock(system_config_semaphore);
    return result;
}

int system_config_get_time_zone(void)
{
    int result;
    semaphore_lock(system_config_semaphore);
    result = sceScfGetTimeZone();
    semaphore_unlock(system_config_semaphore);
    return result;
}

void system_config_set_all(char *arg0)
{
    semaphore_lock(system_config_semaphore);
    scf_set_devkit_settings((void *)arg0);
    semaphore_unlock(system_config_semaphore);
}
