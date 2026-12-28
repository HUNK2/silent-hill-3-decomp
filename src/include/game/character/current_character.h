#ifndef SH3_GAME_CHARACTER_CURRENT_CHARACTER_H
#define SH3_GAME_CHARACTER_CURRENT_CHARACTER_H

/* Functions of game/character/current_character.c. */
unsigned short current_character_get_id(void);
int current_character_get_position(void *p);
int current_character_get_light_origin(void *arg0);
void *current_character_get_cluster_table(void);
int current_character_get_cluster_animation(void);
int current_character_is_101_103_or_103a(void);
int current_character_is_not_mry(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   current_character_set,
   current_character_get,
   current_character_get_kind. */

#endif
