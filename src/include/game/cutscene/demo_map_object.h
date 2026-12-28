#ifndef SH3_GAME_CUTSCENE_DEMO_MAP_OBJECT_H
#define SH3_GAME_CUTSCENE_DEMO_MAP_OBJECT_H

/* Functions of game/cutscene/demo_map_object.c. */
void cutscene_map_part_collect(void);
int cutscene_map_part_get_count(void);
int cutscene_map_part_get_number(int i);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   cutscene_map_part_get_keys,
   cutscene_map_part_get_matrix. */

#endif
