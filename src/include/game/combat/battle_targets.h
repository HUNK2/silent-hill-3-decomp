#ifndef SH3_GAME_COMBAT_BATTLE_TARGETS_H
#define SH3_GAME_COMBAT_BATTLE_TARGETS_H

/* Functions of game/combat/battle_targets.c. */
void battle_test_line_to_point(int arg0, int arg1, int arg2);
int battle_can_keep_target(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   battle_test_line_to_target,
   battle_collect_targets,
   battle_select_target,
   battle_select_next_target,
   battle_get_look_targets,
   battle_get_listed_target,
   battle_get_enemy_target,
   battle_find_downed_enemy. */

#endif
