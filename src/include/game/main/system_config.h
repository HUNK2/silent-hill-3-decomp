#ifndef SH3_GAME_MAIN_SYSTEM_CONFIG_H
#define SH3_GAME_MAIN_SYSTEM_CONFIG_H

/* Functions of game/main/system_config.c. */
void system_config_init(void);
int system_config_get_aspect(void);
int system_config_get_date_format(void);
int system_config_get_language(void);
int system_config_get_spdif(void);
int system_config_get_summer_time(void);
int system_config_get_time_format(void);
int system_config_get_time_zone(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   system_config_convert_to_local_time,
   system_config_set_all. */

#endif
