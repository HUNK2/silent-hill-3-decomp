#ifndef SH3_GAME_MODEL_CHARACTER_MODEL_DRAW_H
#define SH3_GAME_MODEL_CHARACTER_MODEL_DRAW_H

/* Functions of game/model/character_model_draw.c. */
unsigned model_get_packed_fog_color(void);
int model_data_get_bone_count(int *p);
int model_data_get_bone_parents(int arg0);
int model_data_get_cluster_count(int *p);
void model_draw_load_program(void);
void model_draw_setup_camera(void);
void model_draw_add_state_packets(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   model_draw_character. */

#endif
