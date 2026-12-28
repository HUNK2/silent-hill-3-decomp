#ifndef SH3_GAME_MAP_MAP_VU_PROGRAM_H
#define SH3_GAME_MAP_MAP_VU_PROGRAM_H

/* Functions of game/map/map_vu_program.c. */
void map_vu_save_layer_flag(void);
void map_vu_set_light_counts(int arg0, int arg1, int arg2);
void *map_vu_get_program(void);
int map_vu_entry_stop(void);
int map_vu_entry_material(void);
int map_vu_entry_lit_fixed_alpha(void);
int map_vu_entry_unlit(void);
int map_vu_entry_lit(void);
int map_vu_entry_baked_light(void);
int map_vu_entry_baked_fixed_alpha(void);
int map_vu_entry_node(void);
void map_vu_build_lists(void *input);
void *map_vu_get_transparent_program(void);
int map_vu_entry_transparent_matrices(void);
void map_vu_get_transparent_offsets(int arg0, int arg1, int *arg2, int *arg3);
int map_vu_get_transparent_strip_limit(int arg0, int arg1);
void map_vu_list_transparent(void *arg, int unused2);
void map_vu_write_program_upload(unsigned **cursor);
void *map_vu_get_matrices(void);
void *map_vu_get_constants(void);
int map_vu_set_color_limit(char *x);
void map_vu_set_fog_terms(float arg0, float arg1, float arg2, float arg3, float unused5, float unused6, float unused7, float unused8);
int map_vu_get_node_entry(void);
void map_vu_init(void);
void map_vu_load_layer_constants(void);
void map_vu_set_matrices(char *arg0, char *arg1, const void *unused3);
int map_vu_get_strip_limit(void);
int map_vu_get_strip_output_start(void);
int map_vu_get_strip_output_second(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   map_vu_list_lit,
   map_vu_list_lit_view_alpha,
   map_vu_list_lit_fog,
   map_vu_list_unlit,
   map_vu_list_lit_highlight,
   map_vu_list_lit_bump,
   map_vu_list_lit_bump_highlight,
   map_vu_set_list_builder,
   map_vu_write_group_link,
   map_vu_write_end_tag,
   map_vu_write_matrices,
   map_vu_write_constants,
   map_vu_update_view,
   map_vu_select_strip_layout. */

#endif
