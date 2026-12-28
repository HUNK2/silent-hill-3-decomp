#ifndef SH3_GAME_CUTSCENE_DEMO_CHARACTER_H
#define SH3_GAME_CUTSCENE_DEMO_CHARACTER_H

/* Functions of game/cutscene/demo_character.c. */
int cutscene_character_count_same_id(int target, int count);
void cutscene_character_release_hook_empty(void);
void cutscene_character_collect(void);
void cutscene_bone_build_matrices(char *p, int n);
int cutscene_character_find_track(int first, int second);
int cutscene_character_get_count(void);
int cutscene_character_get_kind(int i);
int cutscene_character_get_number(int i);
void cutscene_character_apply_end_empty(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   cutscene_character_get_bone_keys,
   cutscene_bone_use_current_key,
   cutscene_bone_use_next_key,
   cutscene_bone_blend_keys,
   cutscene_character_get_transform. */

#endif
