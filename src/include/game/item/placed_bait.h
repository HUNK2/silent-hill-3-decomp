#ifndef SH3_GAME_ITEM_PLACED_BAIT_H
#define SH3_GAME_ITEM_PLACED_BAIT_H

#include "vector.h"

/* Functions of game/item/placed_bait.c. */
void placed_bait_reset(void);
void placed_bait_clear_all(void);
void placed_bait_prune(void);
int placed_bait_free_enemy_slot(void);
int placed_bait_find_free_slot(void);
void placed_bait_get_position(int index, Vector *out);
void placed_bait_set_amount(char *index, float volume);
float placed_bait_get_amount(char *index);
void placed_bait_rewind(void);
int placed_bait_count(void);
void placed_bait_remove_distant(void);
int placed_bait_get_restore_flag(void);
void placed_bait_set_restore_flag(int x);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   placed_bait_spawn,
   placed_bait_set_position,
   placed_bait_get_next. */

#endif
