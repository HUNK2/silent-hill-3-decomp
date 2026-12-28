#ifndef SH3_GAME_MODEL_MODEL_VU1_RENDERER_H
#define SH3_GAME_MODEL_MODEL_VU1_RENDERER_H

/* Functions of game/model/model_vu1_renderer.c. */
void model_transparent_init_reversed_packet(unsigned char *p);
void model_transparent_init_packet_set(int arg0);
void model_transparent_load_program(void);
void model_transparent_update_constants(void);
void model_transparent_swap_program_slot(void *unused1, int unused2);
void model_transparent_send_packet(void);
void model_transparent_fetch_vertices(void);
void model_transparent_init_packets(void);
void model_draw_transparent_parts(char *arg0, char *arg1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   model_transparent_init_plain_packet,
   model_transparent_init_highlight_packet,
   model_transparent_init_layered_packet,
   model_transparent_add_part_vertices,
   model_transparent_add_part_lights,
   model_transparent_add_final_program,
   model_transparent_emit_strips,
   model_transparent_emit_highlight_strips,
   model_transparent_emit_layer_strips,
   model_transparent_emit_fade_layer_strips,
   model_transparent_emit_reversed_strips,
   model_transparent_build_layered_part,
   model_draw_layered_part,
   model_transparent_build_part,
   model_draw_part,
   model_transparent_draw_part_list. */

#endif
