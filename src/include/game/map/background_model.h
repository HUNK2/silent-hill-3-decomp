#ifndef SH3_GAME_MAP_BACKGROUND_MODEL_H
#define SH3_GAME_MAP_BACKGROUND_MODEL_H

/* Functions of game/map/background_model.c. */
unsigned char *background_get_slot(int arg0);
int background_get_room_key(void);
void *background_slot_get_data(void *const *p);
int background_slot_get_transparent_data(int *p);
void *background_get_data(int arg0);
unsigned int background_slot_get_global_texture(unsigned int *p, int i);
short background_slot_get_mode(short *p);
int background_get_nodes(int arg0);
void background_init_slots(void);
void background_set_ramp_from_threshold(const float *a, float *b);
int background_encode_visibility_key(int type, int val);
void background_slot_free_textures(int arg0);
void background_init_slot_textures(void);
void *background_get_billboard_data(int arg0);
void background_load_map(void *context, int kind, int id);
void background_get_corner_points(char *arg0, char *arg1);
int background_has_streamed_slot(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   background_write_strip_colored,
   background_free_slot,
   background_write_texture_packet,
   background_set_bump_params,
   background_write_material_packet,
   background_write_strip,
   background_write_strip_bump,
   background_write_strip_call,
   background_transparent_write_strip,
   background_add_moving_part,
   background_write_matrix_change,
   background_build_global_texture_parts,
   background_build_local_texture_parts,
   background_build_transparent_parts,
   background_build_model. */

#endif
