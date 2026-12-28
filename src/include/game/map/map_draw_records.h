#ifndef SH3_GAME_MAP_MAP_DRAW_RECORDS_H
#define SH3_GAME_MAP_MAP_DRAW_RECORDS_H

/* Functions of game/map/map_draw_records.c. */
void background_material_init_pool(void);
char *background_material_get_vu_data(char *p);
void background_transparent_record_init_pool(void);
char *background_transparent_record_get_layout(char *p);
char *background_transparent_record_get_ramp(char *p);
void background_transparent_record_update_all(int unused1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   background_material_alloc,
   background_material_create,
   background_material_free,
   background_material_free_list,
   background_transparent_record_alloc,
   background_transparent_record_create,
   background_transparent_free_list_records,
   background_transparent_record_set_ramp. */

#endif
