#ifndef SH3_GAME_MODEL_MODEL_VU1_CHAIN_RENDERER_H
#define SH3_GAME_MODEL_MODEL_VU1_CHAIN_RENDERER_H

/* Functions of game/model/model_vu1_chain_renderer.c. */
void model_vu1_upload_program(void);
void model_vu1_init_constant_packets(unsigned char *base);
void model_vu1_init_strip_packets(unsigned int arg0);
void model_vu1_init_packet_templates(void);
void model_vu1_update_constants(void);
void model_vu1_add_draw_state(void *a0, int id);
void model_vu1_add_fog_color_packet(int a0);
void model_vu1_add_layer_pass(int arg0, int arg1);
void model_vu1_add_layer_pass_fade(int arg0, int arg1);
void model_vu1_add_layer_pass_mode_2(int arg0, int arg1);
void model_vu1_add_layered_draws(int arg0, int arg1);
void model_vu1_add_layered_draws_fade(int arg0, int arg1);
void model_vu1_add_layered_draws_mode_2(int arg0, int arg1);
void model_vu1_add_unfogged_draws(int arg0, int arg1);
void model_vu1_add_local_fog(int arg0, int arg1);
void model_draw_opaque_parts(char *arg0, char *arg1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   model_vu1_add_part_vertices,
   model_vu1_add_part_lights,
   model_vu1_add_strip_draws,
   model_vu1_add_highlight_pass,
   model_vu1_add_layered_part,
   model_vu1_add_fogged_strip_draws,
   model_vu1_add_part,
   model_vu1_draw_opaque_parts. */

#endif
