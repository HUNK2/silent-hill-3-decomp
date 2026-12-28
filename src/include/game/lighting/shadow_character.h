#ifndef SH3_GAME_LIGHTING_SHADOW_CHARACTER_H
#define SH3_GAME_LIGHTING_SHADOW_CHARACTER_H

#include "vector.h"

/* Functions of game/lighting/shadow_character.c. */
int shadow_character_get_part_slot(unsigned short event, int argument);
int shadow_character_get_aid_part_slot(int id);
int shadow_invert_matrix(Matrix *result, const Matrix *input);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   shadow_character_init,
   shadow_character_build_packets_from_data,
   shadow_character_build_packets,
   shadow_character_build_split_packets,
   shadow_character_build_shared_setup,
   shadow_character_build_plain_call_chain,
   shadow_character_build_call_chain,
   shadow_character_build_split_call_chain,
   shadow_character_update_mode_4,
   shadow_character_update_mode_0,
   shadow_character_update_directional,
   shadow_character_build_area_packets,
   shadow_character_update_area,
   shadow_character_get_height_range. */

#endif
