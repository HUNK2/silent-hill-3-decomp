#ifndef SH3_GAME_ENEMY_ENEMY_MANAGER_H
#define SH3_GAME_ENEMY_ENEMY_MANAGER_H

#include "vector.h"

/* Functions of game/enemy/enemy_manager.c. */
void enemy_clear_slots(void);
void enemy_reset_shared_state(void);
void enemy_reset_shared_signals(void);
void enemy_update_all(void);
int enemy_count_by_kind(unsigned arg0);
void enemy_restore_all(void);
void enemy_resume(int a0, int a1);
void enemy_suspend(unsigned model, unsigned part);
int enemy_is_active(int first, int second);
void enemy_cutscene_callback_none(void);
unsigned int enemy_test_shared_flags(unsigned int x);
void enemy_set_shared_flag_6(void *unused1);
void enemy_clear_shared_flag_6(void *unused1);
void enemy_set_shared_flag_7(void *unused1);
void enemy_clear_shared_flag_7(void *unused1);
int enemy_is_down(unsigned char *object0);
void enemy_set_boss_defeated(unsigned int n);
int enemy_is_boss_defeated(unsigned i);
int enemy_play_heard_sound(int sound, const float *position, int channel, float gain);
void enemy_clear_heard_sound(void);
int enemy_is_line_blocked(int arg0, int arg1, int arg2);
int enemy_is_in_sector(const Vector *point, const Vector *origin, float heading, float halfAngle, float maxDistance);
int enemy_is_in_ring_sector(const Vector *point, const Vector *origin, float heading, float halfAngle, float minDistance, float maxDistance);
int enemy_is_in_clear_sector(const void *scene, const Vector *point, const Vector *origin, float heading, float halfAngle, float minDistance, float maxDistance);
int enemy_consume_bait(void *p, float rate);
int enemy_get_shared_alert(float *position);
void enemy_resume_by_kind(unsigned char *object0);
void enemy_suspend_by_kind(unsigned char *object0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   enemy_create,
   enemy_delete,
   enemy_find_by_kind,
   enemy_set_update_callback,
   enemy_update_death_time,
   enemy_get_death_time,
   enemy_get_down_time,
   enemy_get_heard_sound,
   enemy_find_nearest_lure,
   enemy_find_nearest_bait,
   enemy_set_shared_alert,
   enemy_clear_shared_alert,
   enemy_init_by_kind,
   enemy_restore_by_kind. */

#endif
