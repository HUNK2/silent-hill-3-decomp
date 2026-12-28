#ifndef SH3_GAME_CHARACTER_CHARACTER_SPAWN_H
#define SH3_GAME_CHARACTER_CHARACTER_SPAWN_H

#include "vector.h"

/* Functions of game/character/character_spawn.c. */
int character_get_room_distance(int a0, int a1);
void character_delete_enemies_on_map_change(int first, int second);
int character_ensure_player(void);
void character_update_placement(void);
void character_request_placement(void);
void character_update_placement_by_distance(void);
void character_suspend_enemy(int arg0);
int character_has_living_enemy(void);
void character_create_weapon_and_mirrors(void);
void character_evict_farthest_enemy(void);
int character_placement_is_needed(short *entry);
int character_placement_can_spawn(short *entry);
int enemy_get_first_room_lure(char *arg0);
int enemy_get_next_room_lure(Quad *out);
int character_placement_is_in_room(int id);
int character_clear_suspended_enemies(void);
void character_suspend_active_enemies(void);
void character_resume_suspended_enemies(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   room_graph_get_distance,
   character_delete_placed_enemy,
   character_is_spawn_allowed,
   character_spawn,
   character_can_spawn_entry,
   character_placement_is_near_player. */

#endif
