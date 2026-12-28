#ifndef SH3_GAME_MAP_MAP_PART_FLAGS_H
#define SH3_GAME_MAP_MAP_PART_FLAGS_H

/* Functions of game/map/map_part_flags.c. */
void background_reset_part_flags(void);
void background_set_part_flags(int x);
int background_get_part_flags(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   background_get_locator_matrices. */

#endif
