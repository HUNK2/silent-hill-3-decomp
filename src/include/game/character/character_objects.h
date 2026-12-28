#ifndef SH3_GAME_CHARACTER_CHARACTER_OBJECTS_H
#define SH3_GAME_CHARACTER_CHARACTER_OBJECTS_H

#include "vector.h"

/* Functions of game/character/character_objects.c. */
void character_set_player(void *object);
void character_init_defaults(int arg0);
int character_reset_next_id(void);
int character_delete(int a0, int a1);
void character_delete_all_enemies(void);
void character_init_pool(void);
int character_list_active(int *arg0);
unsigned int character_count_free(void);
void character_before_update_empty(void);
void character_restore_from_save(char *arg0);
void character_get_joint_matrix(float *out, short kind, short id, unsigned index);
void character_get_ground_info(Vector *first, Vector *second, float *scale, int row, int column);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   character_list_insert_sorted,
   character_list_push_front,
   character_install_handler,
   character_create,
   character_get_first,
   character_get_player,
   character_attach_model,
   character_restore_all,
   character_allocate,
   character_free,
   character_create_model_instance,
   character_list_all,
   character_find,
   character_save_all. */

#endif
