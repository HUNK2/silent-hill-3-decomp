/* effect/effect_texture_list: 0x001c2900 to 0x001c2920. The grouping is likely. */

#include "game/effect/effect_texture_list.h"

extern char effect_texture_file_table;
extern char effect_texture_state_table;

 void * effect_get_texture_files(void) { return &effect_texture_file_table; }

 void * effect_get_texture_states(void) { return &effect_texture_state_table; }

/* Signature provisional. */ int effect_get_texture_count(void) { return 0xb; }
